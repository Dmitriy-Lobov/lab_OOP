#include "shapecountdelegate.h"
#include <QPainter>
#include <QtMath>

ShapeCountDelegate::ShapeCountDelegate(QObject* parent) : QStyledItemDelegate(parent) {}

void ShapeCountDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const {
    painter->save();

    //Рисуем фон ячейки
    if (option.state & QStyle::State_Selected) {
        painter->fillRect(option.rect, option.palette.highlight());
    } else {
        painter->fillRect(option.rect, option.palette.base());
    }

    // Колонки: 0-id, 1-type, 2-width, 3-height, 4-x, 5 y, 6-type_count
    int row = index.row();
    auto* model = index.model();
    QString type = model->index(row, 1).data().toString();
    int count = model->index(row, 6).data().toInt();

    // Определяем количество иконок по правилам задания
    int iconsCount = 1;
    if (count >= 4 && count <= 10) iconsCount = 2;
    else if (count > 10) iconsCount = 3;

    //рисуем икнки
    qreal cellW = option.rect.width();
    qreal cellH = option.rect.height();
    qreal iconSize = qMin(cellH - 6, cellW / (iconsCount + 1) - 4);
    qreal spacing = (cellW - iconsCount * iconSize) / (iconsCount + 1);

    painter->setPen(QPen(Qt::black, 1));
    painter->setBrush(QBrush(QColor(100, 150, 220)));

    for (int i = 0; i < iconsCount; ++i) {
        qreal x = option.rect.x() + spacing + i * (iconSize + spacing);
        qreal y = option.rect.y() + (cellH - iconSize) / 2;
        QRectF iconRect(x, y, iconSize, iconSize);

        if (type == "rectangle") {
            painter->drawRect(iconRect);
        } else if (type == "ellipse") {
            painter->drawEllipse(iconRect);
        } else if (type == "polygon") {
            QPolygonF poly;
            int sides = 6;
            qreal cx = iconRect.center().x();
            qreal cy = iconRect.center().y();
            qreal r = iconSize / 2;
            for (int j = 0; j < sides; ++j) {
                qreal angle = 2 * M_PI * j / sides;
                poly << QPointF(cx + r * qCos(angle), cy + r * qSin(angle));
            }
            painter->drawPolygon(poly);
        }
    }

    painter->restore();
}
