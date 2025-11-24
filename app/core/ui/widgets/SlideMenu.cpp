#include "SlideMenu.h"

// #include <QPropertyAnimation>
#include <QEvent>
#include <QVBoxLayout>

SlideMenu::SlideMenu(QWidget *parent, int layoutWidth, Position menuPosition)
    : QWidget(parent),
      parent(parent),
      menuPosition(menuPosition),
      layoutWidth(layoutWidth),
      animation(new QPropertyAnimation(this, "pos", this)),
      contentWidget(new QWidget(this)) {
    parent->installEventFilter(this);
    setFixedWidth(layoutWidth);

    (menuPosition == LEFT) ? move(-width(), 0) : move(parent->width() + width(), 0);

    animation->setDuration(300);
    animation->setEasingCurve(QEasingCurve::OutCubic);

    QColor bgColor = palette().color(QPalette::Window);
    bgColor.setAlpha(225);
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, bgColor);
    setPalette(pal);
    setAttribute(Qt::WA_StyledBackground);

    show();
    raise();
}

void SlideMenu::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);

    if (contentWidget) {
        auto scrollArea = contentWidget->findChild<QScrollArea *>();
        if (scrollArea) {
        }
    }
}

bool SlideMenu::isVisibleOnScreen() const { return (menuPosition == RIGHT) ? pos().x() < parent->width() : pos().x() >= 0; }

void SlideMenu::open() {
    if (isShown) return;
    isShown = true;
    raise();
    animation->stop();

    QPoint start = pos();
    QPoint end = (menuPosition == RIGHT) ? QPoint(parent->width() - width(), 0) : QPoint(0, 0);

    startAnimation(start, end);
}

void SlideMenu::close() {
    if (!isShown) return;
    isShown = false;
    raise();
    animation->stop();

    QPoint start = pos();
    QPoint end = (menuPosition == RIGHT) ? QPoint(parent->width(), 0) : QPoint(-width(), 0);

    startAnimation(start, end);
}

void SlideMenu::toggle() {
    isShown = !isShown;
    raise();
    animation->stop();

    QPoint start = pos();
    QPoint end = (menuPosition == RIGHT) ? (!isShown ? QPoint(parent->width(), 0) : QPoint(parent->width() - width(), 0))
                                         : (!isShown ? QPoint(-width(), 0) : QPoint(0, 0));
    startAnimation(start, end);
}

void SlideMenu::startAnimation(QPoint start, QPoint end) {
    animation->setStartValue(start);
    animation->setEndValue(end);
    animation->start();
}

void SlideMenu::setContentLayout(QLayout *layout) {
    contentWidget->setLayout(layout);
    contentWidget->setFixedSize(layoutWidth, height());
    contentWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);

    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(contentWidget);
    setLayout(mainLayout);
}

void SlideMenu::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);

    if (contentWidget) {
        contentWidget->setFixedHeight(height());
    }
}

bool SlideMenu::eventFilter(QObject *watched, QEvent *event) {
    if (watched == parent && event->type() == QEvent::Resize) {
        if (contentWidget) {
            contentWidget->setFixedHeight(height());
        }

        if (menuPosition == RIGHT) {
            (isShown) ? move(parent->width() - width(), 0) : move(parent->width(), 0);
        }
    }

    return QWidget::eventFilter(watched, event);
}
