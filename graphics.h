#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <QGraphicsObject>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QList>
#include <QStyleOption>

class ConnectionItem;

// Базовый класс для всех фигур
class ShapeItem : public QGraphicsObject {
    Q_OBJECT
public:
    ShapeItem(qreal width, qreal height, QGraphicsItem* parent = nullptr);

    // Переопределяем методы QGraphicsObject
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    virtual QString shapeType() const = 0;
    virtual void drawShape(QPainter *painter, const QRectF &rect) const = 0;

    // Геттеры для размеров
    qreal width() const { return m_width; }
    qreal height() const { return m_height; }

    // ID в базе данных
    int databaseId() const { return m_dbId; }
    void setDatabaseId(int id) { m_dbId = id; }

    // Управление связями
    void addConnection(ConnectionItem* conn);
    void removeConnection(ConnectionItem* conn);
    const QList<ConnectionItem*>& connections() const { return m_connections; }

signals:
    void clicked(ShapeItem* self); // Сигнал при клике на фигуру

protected:
    // Вызывается при измменении свйств элемента
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

    qreal m_width;
    qreal m_height;

private:
    int m_dbId = -1;    // ID в БД
    QList<ConnectionItem*> m_connections;   // Список связанных линий
};

// Прямоугольник
class RectangleItem : public ShapeItem {
public:
    RectangleItem(qreal width, qreal height, QGraphicsItem* parent = nullptr);
    QString shapeType() const override { return "rectangle"; }
    void drawShape(QPainter *painter, const QRectF &rect) const override;
};

// Эллипс
class EllipseItem : public ShapeItem {
public:
    EllipseItem(qreal width, qreal height, QGraphicsItem* parent = nullptr);
    QString shapeType() const override { return "ellipse"; }
    void drawShape(QPainter *painter, const QRectF &rect) const override;
};

// Многоугольник
class PolygonItem : public ShapeItem {
public:
    PolygonItem(qreal width, qreal height, QGraphicsItem* parent = nullptr);
    QString shapeType() const override { return "polygon"; }
    void drawShape(QPainter *painter, const QRectF &rect) const override;
};

// Класс для линий-связей
class ConnectionItem : public QGraphicsObject {
    Q_OBJECT
public:
    ConnectionItem(ShapeItem* source, ShapeItem* dest, QGraphicsItem* parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    ShapeItem* source() const { return m_source; }
    ShapeItem* dest() const { return m_dest; }

    int databaseId() const { return m_dbId; }
    void setDatabaseId(int id) { m_dbId = id; }

    void updateLine();

private:
    ShapeItem* m_source;    // Фигура источник
    ShapeItem* m_dest;  // Фигура-приёмник
    int m_dbId = -1;
    QPointF m_lineStart;    // Начальная точка линии
    QPointF m_lineEnd;  // Конечная точка
};

#endif
