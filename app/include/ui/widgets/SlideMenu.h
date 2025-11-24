#pragma once

#include <QPropertyAnimation>
#include <QScrollArea>
#include <QWidget>

class SlideMenu : public QWidget {
    Q_OBJECT
public:
    enum Position { LEFT, RIGHT };

    SlideMenu(QWidget *parent, int width, Position menuPosition);
    void close();
    void open();
    void toggle();

    void setContentLayout(QLayout *layout);

    bool isVisibleOnScreen() const;

    bool isShown = false;

protected:
    void showEvent(QShowEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    QWidget *parent;
    Position menuPosition;
    int layoutWidth;

    QPropertyAnimation *animation;
    QWidget *contentWidget;

    void startAnimation(QPoint start, QPoint end);
};
