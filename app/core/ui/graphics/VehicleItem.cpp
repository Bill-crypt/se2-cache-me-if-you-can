#include "VehicleItem.h"

#include <QPainter>
#include <QTransform>
#include <cmath>

VehicleItem::VehicleItem(QGraphicsView *parent, Vehicle *vehicle, Orientation orientation, std::string texturePath)
    : parent(parent), vehicle(vehicle), orientation(orientation), texturePath(texturePath) {
    setData(0, "VehicleItem");

    //float vehicleWidth = vehicle->getWidth();
    float vehicleLength = vehicle->getLength();
    float vehicleHeight = vehicle->getHeight();

    setCacheMode(QGraphicsItem::DeviceCoordinateCache);  // prevent artefacts

    texture.load(QString::fromStdString(texturePath));

    texture = texture.scaled(vehicleLength, vehicleHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    setTransformOriginPoint(vehicleLength / 2, vehicleHeight / 2);

    createWheels();
    createContour();
}

VehicleItem::~VehicleItem() {
    delete frontWheel;
    delete rearWheel;
}

void VehicleItem::createWheels() {
    if (texturePath.find("a-class") != std::string::npos) {
        rearPercentage = 0.0769;
        frontPercentage = 0.7038;
        yPercentage = 0.5347;
        wheelSizePercentage = 0.4514;
    } else if (texturePath.find("s-class") != std::string::npos) {
        rearPercentage = 0.1383;
        frontPercentage = 0.7462;
        yPercentage = 0.5267;
        wheelSizePercentage = 0.4667;
    } else if (texturePath.find("g-class") != std::string::npos) {
        rearPercentage = 0.0996;
        frontPercentage = 0.7075;
        yPercentage = 0.6020;
        wheelSizePercentage = 0.3929;
    } else if (texturePath.find("sprinter") != std::string::npos) {
        rearPercentage = 0.1930;
        frontPercentage = 0.8430;
        yPercentage = 0.7609;
        wheelSizePercentage = 0.1957;
    } else {
        return;
    }

    wheelPositions[0] = {(int)round(vehicle->getLength() * rearPercentage), (int)round(vehicle->getHeight() * yPercentage)};
    wheelPositions[1] = {(int)round(vehicle->getLength() * frontPercentage), (int)round(vehicle->getHeight() * yPercentage)};
    wheelSize = (int)(vehicle->getHeight() * wheelSizePercentage);

    for (size_t i = 0; i < wheelPositions.size(); ++i) {
        QPixmap sourceWheel = texture.copy(QRect(wheelPositions[i][0], wheelPositions[i][1], wheelSize, wheelSize));
        QPixmap circularWheel(sourceWheel.size());
        circularWheel.fill(Qt::transparent);

        QPainter painter(&circularWheel);
        painter.setRenderHint(QPainter::Antialiasing);

        QPainterPath path;
        path.addEllipse(sourceWheel.rect());
        painter.setClipPath(path);
        painter.drawPixmap(0, 0, sourceWheel);
        painter.setBrush(QBrush(QColor::fromRgbF(255, 0, 0)));
        painter.end();

        if (i == 0) {
            rearWheel = new QGraphicsPixmapItem(circularWheel, this);
            rearWheel->setTransformOriginPoint(circularWheel.width() / 2, circularWheel.height() / 2);
            rearWheel->setPos(wheelPositions[0][0], wheelPositions[0][1]);
        } else {
            frontWheel = new QGraphicsPixmapItem(circularWheel, this);
            frontWheel->setTransformOriginPoint(circularWheel.width() / 2, circularWheel.height() / 2);
            frontWheel->setPos(wheelPositions[1][0], wheelPositions[1][1]);
        }
    }
}

void VehicleItem::createContour() {
    QImage image = texture.toImage();

    for (int x = 0; x < image.width(); x++) {
        for (int y = 0; y < image.height(); y++) {
            if (qAlpha(image.pixel(x, y)) > 0) {
                vehicleContourPoints.append(QPointF(x, y));
                break;
            }
        }
    }

    vehicleContourPath = new QPainterPath();
    if (!vehicleContourPoints.isEmpty()) {
        vehicleContourPath->moveTo(vehicleContourPoints[0]);
        for (int i = 1; i < vehicleContourPoints.size(); ++i) {
            vehicleContourPath->lineTo(vehicleContourPoints[i]);
        }
    }
    vehicleContourPath->translate(0, contourOffset);

    qreal centerX = vehicleContourPath->boundingRect().center().x();
    QTransform transform;
    transform.translate(centerX, 0);
    transform.scale(1.1, 1.0);
    transform.translate(-centerX, 0);

    *vehicleContourPath = transform.map(*vehicleContourPath);

    // override initial points with transformed ones
    vehicleContourPoints.clear();
    for (int i = 0; i < vehicleContourPath->elementCount(); ++i) {
        QPainterPath::Element elem = vehicleContourPath->elementAt(i);
        vehicleContourPoints.append(QPointF(elem.x, elem.y));
    }

    vehicleContour = new QGraphicsPathItem(*vehicleContourPath);
}

QRectF VehicleItem::boundingRect() const {
    QRectF r = vehicleContourPath->boundingRect();

    return showContour ? QRectF(r.left(), contourOffset, r.right() - r.left(), vehicle->getHeight() + contourOffset * -1)
                       : QRectF(0, 0, vehicle->getLength(), vehicle->getHeight());
}

void VehicleItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) {
    painter->drawPixmap(0, 0, texture);

    if (showContour) {
        painter->setPen(QPen(Qt::red, 3));
        painter->drawPath(*vehicleContourPath);
    }
    // painter->setPen(QPen(Qt::green, 1));
    // painter->drawRect(boundingRect());
}

void VehicleItem::updateFromVehicle() {
    setPos(vehicle->getX(), vehicle->getY());

    int rotation = vehicle->getSpeed() * 2.5;
    if (vehicle->getSpeed() > 0) {
        rearWheel->setRotation(rearWheel->rotation() + rotation);
        frontWheel->setRotation(frontWheel->rotation() + rotation);
    } else if (vehicle->getSpeed() < 0) {
        rotation *= -1;
        rearWheel->setRotation(rearWheel->rotation() - rotation);
        frontWheel->setRotation(frontWheel->rotation() - rotation);
    }
}

void VehicleItem::toggleContour() {
    prepareGeometryChange();
    showContour = !showContour;
    update();
}

std::vector<std::vector<int>> VehicleItem::getWheelPositions() { return wheelPositions; }

int VehicleItem::getWheelSize() { return wheelSize; }
