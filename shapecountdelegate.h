#ifndef SHAPECOUNTDELEGATE_H
#define SHAPECOUNTDELEGATE_H

#include <QStyledItemDelegate>
//делегат для отрисовки иконок в колонке
class ShapeCountDelegate : public QStyledItemDelegate {
public:
    ShapeCountDelegate(QObject* parent = nullptr);
    // Переопределяем метод отрисовки ячейки
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

#endif
