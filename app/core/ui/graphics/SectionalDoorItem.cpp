#include "SectionalDoorItem.h"

SectionalDoorItem::SectionalDoorItem(int segmentWidth, int height, Position position, QGraphicsItem* parent)
    : QGraphicsItem(parent),
      m_opening(false),
      m_progress(0.0),
      m_segmentWidth(segmentWidth),
      m_segmentHeight(height / segmentCount),
      m_height(height) {
        
    for (int i = 0; i < segmentCount; i++) {
        auto* segment = new SectionalDoorSegmentItem(segmentWidth, m_segmentHeight, m_segmentHeight * i, this);
        m_segments.push_back(segment);

        QPainterPath segmentPath;
        segmentPath.moveTo(0, m_segmentHeight * i);
        segmentPath.lineTo(0, 0);
        (position == LEFT) ? segmentPath.arcTo(0, -m_segmentHeight, m_segmentHeight * 2, m_segmentHeight * 2, 180, -90)
                           : segmentPath.arcTo(0, m_segmentHeight, -m_segmentHeight * 2, -m_segmentHeight * 2, 180, 90);

        (position == LEFT) ? segmentPath.lineTo(m_segmentHeight * (segmentCount - i), -m_segmentHeight)
                           : segmentPath.lineTo(-m_segmentHeight * (segmentCount - i), -m_segmentHeight);

        m_segmentsPaths.push_back(segmentPath);
    }

    connect(&m_timer, &QTimer::timeout, this, &SectionalDoorItem::advanceAnimation);
}

void SectionalDoorItem::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) {
    Q_UNUSED(painter);
}

QRectF SectionalDoorItem::boundingRect() const { return QRectF(0, 0, m_segmentWidth, m_height); }

void SectionalDoorItem::open() {
    m_opening = true;
    m_timer.start(16);
}

void SectionalDoorItem::close() {
    m_opening = false;
    m_timer.start(16);
}

bool SectionalDoorItem::isOpen() { return m_opening; }

void SectionalDoorItem::advanceAnimation() {
    m_progress += (m_opening ? 0.005 : -0.005);
    m_progress = qBound(0.0, m_progress, 1.0);

    if (m_progress == 0.0 || m_progress == 1.0) m_timer.stop();

    updatePositions();
}

void SectionalDoorItem::updatePositions() {
    if (m_progress <= 0) return;
    for (int i = 0; i < (int)m_segments.size(); i++) {
            QPointF pos = m_segmentsPaths.at(i).pointAtPercent(m_progress);
            qreal angle = m_segmentsPaths.at(i).angleAtPercent(m_progress) - 90;

            m_segments.at(i)->setPos(pos);
            m_segments.at(i)->setRotation(-angle);
    }
}
