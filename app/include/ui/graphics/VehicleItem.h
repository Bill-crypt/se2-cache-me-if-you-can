#pragma once

#include <Vehicle.h>

#include <QGraphicsItem>
#include <QGraphicsView>
#include <QPixmap>

class VehicleItem : public QGraphicsItem {
public:
    enum class Block { NO_COLLISON, FRONT, BACK };
    enum class Orientation { TOP, SIDE };

    VehicleItem(QGraphicsView* parent, Vehicle* vehicle, Orientation orientation, std::string texturePath);
    ~VehicleItem();

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) override;

    void updateFromVehicle();

    QGraphicsPixmapItem* frontWheel = nullptr;
    QGraphicsPixmapItem* rearWheel = nullptr;

    int contourOffset = -10;
    QVector<QPointF> vehicleContourPoints;
    QPainterPath* vehicleContourPath = nullptr;
    QGraphicsPathItem* vehicleContour = nullptr;

    void toggleContour();
    std::vector<std::vector<int>> getWheelPositions(); // [0] is rear; [1] is front
    int getWheelSize();

private:
    QGraphicsView* parent;
    Vehicle* vehicle;
    Orientation orientation;

    std::string texturePath;
    QPixmap texture;

    bool showContour = false;
    float rearPercentage, frontPercentage, yPercentage, wheelSizePercentage;
    std::vector<std::vector<int>> wheelPositions = {{0, 0}, {0, 0}};
    int wheelSize;

    void createWheels();

    void createContour();
};
