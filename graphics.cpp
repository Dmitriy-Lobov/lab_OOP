#include "graphics.h"
#include <QPen>
#include <QBrush>
#include <QtMath>
#include <QStyleOption>
#include <QStyle>



ShapeItem::ShapeItem(qreal width, qreal height, QGraphicsItem* parent)
    : QGraphicsObject(parent), m_width(width), m_height(height) {
    setFlag(ItemIsMovable); // Разрешаем перемещение мышью
    setFlag(ItemSendsGeometryChanges);  // Отправляем уведомления об изменении геометрии
    setFlag(ItemIsSelectable);  // Разршаем выделение
}

// Границы элемента
QRectF ShapeItem::boundingRect() const {
    return QRectF(0, 0, m_width, m_height).adjusted(-2, -2, 2, 2);
}

// Отрисовка фигуры
void ShapeItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget*) {
    if (option->state & QStyle::State_Selected) {
        // фигура выделяется красным
        painter->setPen(QPen(Qt::red, 2));
    } else {
        painter->setPen(QPen(Qt::black, 1));
    }
    painter->setBrush(QBrush(QColor(200, 220, 255)));   // Голубая заливка
    drawShape(painter, QRectF(0, 0, m_width, m_height));
}


void ShapeItem::addConnection(ConnectionItem* conn) {
    if (!m_connections.contains(conn)) {
        m_connections.append(conn);
    }
}

void ShapeItem::removeConnection(ConnectionItem* conn) {
    m_connections.removeAll(conn);
}

QVariant ShapeItem::itemChange(GraphicsItemChange change, const QVariant &value) {
    if (change == ItemPositionHasChanged) {
        // При перемещении фигуры обновляем все связанные линии
        for (auto* conn : m_connections) {
            conn->updateLine();
        }
    }
    return QGraphicsObject::itemChange(change, value);
}

// Отправляем сигнал о клике
void ShapeItem::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    emit clicked(this);
    QGraphicsObject::mousePressEvent(event);
}


//прямоугольник
RectangleItem::RectangleItem(qreal width, qreal height, QGraphicsItem* parent)
    : ShapeItem(width, height, parent) {}

void RectangleItem::drawShape(QPainter *painter, const QRectF &rect) const {
    painter->drawRect(rect);
}


//Эллипс
EllipseItem::EllipseItem(qreal width, qreal height, QGraphicsItem* parent)
    : ShapeItem(width, height, parent) {}

void EllipseItem::drawShape(QPainter *painter, const QRectF &rect) const {
    painter->drawEllipse(rect);
}

// многоугольник

PolygonItem::PolygonItem(qreal width, qreal height, QGraphicsItem* parent)
    : ShapeItem(width, height, parent) {}

void PolygonItem::drawShape(QPainter *painter, const QRectF &rect) const {
    QPolygonF poly;
    int sides = 6;
    qreal cx = rect.center().x();
    qreal cy = rect.center().y();
    qreal rx = rect.width() / 2;
    qreal ry = rect.height() / 2;
    for (int i = 0; i < sides; ++i) {
        qreal angle = 2 * M_PI * i / sides;
        poly << QPointF(cx + rx * qCos(angle), cy + ry * qSin(angle));
    }
    painter->drawPolygon(poly);
}

//линии связи
ConnectionItem::ConnectionItem(ShapeItem* source, ShapeItem* dest, QGraphicsItem* parent)
    : QGraphicsObject(parent), m_source(source), m_dest(dest) {
    setZValue(-1);
    updateLine();
}

// Область линии с запасом
QRectF ConnectionItem::boundingRect() const {
    return QRectF(m_lineStart, m_lineEnd).normalized().adjusted(-5, -5, 5, 5);
}

void ConnectionItem::paint(QPainter *painter, const QStyleOptionGraphicsItem*, QWidget*) {
    painter->setPen(QPen(Qt::darkGreen, 2));    //зелёная линия толщиной 2px
    painter->drawLine(m_lineStart, m_lineEnd);
}

// пересчёт координат линиии
void ConnectionItem::updateLine() {
    if (!m_source || !m_dest) return;
    QRectF srcRect = m_source->boundingRect();
    QRectF dstRect = m_dest->boundingRect();
    m_lineStart = m_source->scenePos() + srcRect.center();
    m_lineEnd = m_dest->scenePos() + dstRect.center();
    prepareGeometryChange();
    update();
}
