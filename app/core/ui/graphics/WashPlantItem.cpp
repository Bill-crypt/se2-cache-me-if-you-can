#include "WashPlantItem.h"

#include <QBrush>
#include <QFontDatabase>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QPen>
#include <QPixmap>
#include <QPolygonF>
#include <QTextCharFormat>
#include <QTextCursor>

#include "Colors.h"

WashPlantItem::WashPlantItem(QGraphicsView* parent, int length, int height) : parent(parent) {
    setData(0, "WashPlantItem");

    int frameWidth = 15;
    int frameHeight = 50;

    int viewWidth = parent->width();
    int viewHeight = parent->height();

    int xpos = (viewWidth - length) / 2;
    int xposStart = xpos - frameWidth / 2;
    int xposEnd = xpos + length - frameWidth / 2;
    int ypos = viewHeight - height;

    QPixmap tile(":/assets/tile-pattern.jpg");
    tile = tile.scaled(length, height / 5, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QPixmap texture(":/assets/glass-glare.png");

    backWall = new QGraphicsRectItem(xpos + frameWidth / 2, ypos, length - frameWidth, height);
    backWall->setBrush(QBrush(tile));

    int doorHeight = height - frameHeight;
    doorLeft = new SectionalDoorItem(frameWidth, doorHeight, SectionalDoorItem::Position::LEFT);
    doorRight = new SectionalDoorItem(frameWidth, doorHeight, SectionalDoorItem::Position::RIGHT);
    doorLeft->setPos(xposStart, viewHeight - doorHeight);
    doorRight->setPos(xposEnd, viewHeight - doorHeight);

    glassTexture = new QGraphicsRectItem(xpos + frameWidth / 2, ypos, length - frameWidth, height);
    glassTexture->setBrush(QBrush(texture));

    glassOverlay = new QGraphicsRectItem(xpos + frameWidth / 2, ypos, length - frameWidth, height);
    glassOverlay->setBrush(QBrush(Qt::blue));
    glassOverlay->setOpacity(0.1);

    frameLeft = new QGraphicsRectItem(xposStart, ypos, frameWidth, frameHeight);
    frameLeft->setBrush(QColor(Color::Gray500));

    frameTop = new QGraphicsRectItem(xposStart, ypos - frameWidth, length + frameWidth, frameWidth);
    frameTop->setBrush(QColor(Color::Gray500));

    frameRight = new QGraphicsRectItem(xposEnd, ypos, frameWidth, frameHeight);
    frameRight->setBrush(QColor(Color::Gray500));

    QPolygonF roof;
    roof << QPointF(xposStart, ypos - frameWidth) << QPointF(xposStart + 70, ypos - frameWidth - 40)
         << QPointF(xposEnd + frameWidth - 70, ypos - frameWidth - 40) << QPointF(xposEnd + frameWidth, ypos - frameWidth);
    roofItem = new QGraphicsPolygonItem(roof);
    roofItem->setBrush(QColor(Color::Gray600));

    QSize billboardSize(length / 2, 100);
    int billboardDepth = 10;
    QStringList lines = {"CACHE ME IF YOU CAN", "CAR WASH"};
    QString fontFamily = QFontDatabase::applicationFontFamilies(QFontDatabase::addApplicationFont(":/assets/lcddot.ttf")).at(0);
    int fontSize = 48;
    QFont font(fontFamily, fontSize, QFont::Bold);
    int billboardMargin = 30;

    QGraphicsTextItem* tempText = new QGraphicsTextItem(lines[0]);
    tempText->setFont(font);
    while (tempText->boundingRect().width() > billboardSize.width() - billboardMargin && fontSize > 1) {
        fontSize--;
        font.setPointSize(fontSize);
        tempText->setFont(font);
    }
    delete tempText;

    for (const QString& line : lines) {
        auto* item = new QGraphicsTextItem(line);
        auto* effect = new QGraphicsDropShadowEffect;
        effect->setBlurRadius(50);
        effect->setColor(Qt::cyan);
        effect->setOffset(0);
        item->setGraphicsEffect(effect);
        item->setDefaultTextColor(Qt::cyan);
        item->setFont(font);
        textItems.append(item);
    }

    qreal totalHeight = 0;
    for (auto* item : textItems) {
        totalHeight += item->boundingRect().height();
    }

    QPoint billboardOrigin(xpos + billboardSize.width() / 2, ypos - frameWidth - billboardSize.height() - billboardDepth);

    leftStrut = new QGraphicsLineItem(billboardOrigin.x() + billboardSize.width(), billboardOrigin.y() + billboardSize.height() - 40,
                                      billboardOrigin.x() + billboardSize.width() + 10, billboardOrigin.y() + billboardSize.height() - 40 + 30);
    leftStrut->setPen(QPen(Qt::white, 3));

    rightStrut = new QGraphicsLineItem(billboardOrigin.x(), billboardOrigin.y() + billboardSize.height() - 40, billboardOrigin.x() - 10,
                                       billboardOrigin.y() + billboardSize.height() - 40 + 30);
    rightStrut->setPen(QPen(Qt::white, 3));

    billboard = new QGraphicsRectItem(billboardOrigin.x(), billboardOrigin.y(), billboardSize.width(), billboardSize.height());
    billboard->setPen(QPen(Qt::gray));
    billboard->setBrush(Qt::darkGray);

    qreal startY = billboard->rect().y() + (billboard->rect().height() - totalHeight) / 2 + billboardDepth / 2;
    for (auto* item : textItems) {
        qreal x = billboard->rect().x() + billboard->rect().width() / 2 - item->boundingRect().width() / 2;
        item->setPos(x, startY);
        startY += item->boundingRect().height();
    }

    QPen ledPen(Qt::cyan);
    ledPen.setWidth(2);
    QList<qreal> dashes{2, 4, 2, 4};
    ledPen.setDashPattern(dashes);

    ledFrame = new QGraphicsRectItem(billboardOrigin.x() + billboardMargin / 2 - billboardDepth / 2, billboardOrigin.y() + billboardMargin / 2 - 5,
                                     billboardSize.width() - billboardMargin + 10, billboardSize.height() - billboardMargin + 10);
    ledFrame->setPen(ledPen);
    ledFrame->setBrush(Qt::NoBrush);

    // colorCycle = {QColor(Color::Emerald), QColor(Color::Sky), QColor(Color::Blue), QColor(Color::Fuchsia), QColor(Color::Teal)};
    // colorTimer = new QTimer(this);
    // connect(colorTimer, &QTimer::timeout, this, &WashPlantItem::updateColors);
    // colorTimer->start(30);

    // set parents
    backWall->setParentItem(this);
    doorLeft->setParentItem(this);
    doorRight->setParentItem(this);
    frameLeft->setParentItem(this);
    frameTop->setParentItem(this);
    frameRight->setParentItem(this);
    roofItem->setParentItem(this);
    leftStrut->setParentItem(this);
    rightStrut->setParentItem(this);
    billboard->setParentItem(this);

    for (auto textItem : textItems) {
        textItem->setParentItem(this);
    }
}

WashPlantItem::~WashPlantItem() {
    // colorTimer->stop();
}

QRectF WashPlantItem::boundingRect() const { return QRectF(0, 0, 12000, 4100); }

void WashPlantItem::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) {
    Q_UNUSED(painter);
}

void WashPlantItem::updateColors() {
    float speed = 0.05f;
    colorPhase += speed;

    if (colorPhase >= 1.0f) {
        colorPhase = 0.0f;
        colorIndex = (colorIndex + 1) % colorCycle.size();
    }

    int nextIndex = (colorIndex + 1) % colorCycle.size();
    QColor currentColor = interpolateColor(colorCycle[colorIndex], colorCycle[nextIndex], colorPhase);

    for (auto item : textItems) {
        QString text = item->toPlainText();  // alten Text sichern

        item->setDefaultTextColor(currentColor);

        if (auto* effect = qobject_cast<QGraphicsDropShadowEffect*>(item->graphicsEffect())) {
            effect->setColor(currentColor);
        }

        item->setPlainText("");    // Text kurz löschen
        item->setPlainText(text);  // Text neu setzen → übernimmt defaultTextColor
        item->update();
    }
    QPen pen = ledFrame->pen();
    pen.setColor(currentColor);
    ledFrame->setPen(pen);

    // parent->scene()->update();
}

QColor WashPlantItem::interpolateColor(const QColor& c1, const QColor& c2, float t) {
    int r = c1.red() + (c2.red() - c1.red()) * t;
    int g = c1.green() + (c2.green() - c1.green()) * t;
    int b = c1.blue() + (c2.blue() - c1.blue()) * t;
    return QColor(r, g, b);
}

void WashPlantItem::open() {
    doorLeft->open();
    doorRight->open();
}

void WashPlantItem::close() {
    doorLeft->close();
    doorRight->close();
}

bool WashPlantItem::isOpen() { return doorLeft->isOpen() || doorRight->isOpen(); }
