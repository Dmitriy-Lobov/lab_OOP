#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTableView>
#include <QSqlTableModel>
#include <QSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QMap>

class ShapeItem;
class ConnectionItem;

//главное окно приложения
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void addRectangle();    //Слоты для кнопок создания фигур
    void addEllipse();
    void addPolygon();
    void toggleConnectionMode();    // режим соединения фигур линиями
    void onShapeClicked(ShapeItem* shape);
    void applyFilter();    // фильтрация таблицы
    void resetFilter();
    void deleteSelected();    // Удаление выбранной фигуры

private:
    void setupUI(); // Настройка интерфейса
    void createShape(ShapeItem* shape);// Создание фигуры на сцене и в БД
    void createConnection(ShapeItem* src, ShapeItem* dst);  // Создание связи
    void refreshModel();    // Обновление таблицы
    void removeConnectionFromScene(ConnectionItem* conn);// Удаление связи со сцены

    QGraphicsScene* m_scene;// Графическая сцена
    QGraphicsView* m_view;  // Виджет отобржения сцены
    QTableView* m_table;    // Таблица для отображения данных из БД
    QSqlTableModel* m_model;    // Модель данных

    // Элементы управления
    QSpinBox* m_widthSpin;
    QSpinBox* m_heightSpin;
    QPushButton* m_btnConnect;
    QComboBox* m_filterType;
    QSpinBox* m_filterId;
    QSpinBox* m_filterCount;

    bool m_connectionMode = false;  // Флаг режима соединения
    ShapeItem* m_firstShape = nullptr;//первая выбранная фигура для соединения

    // Словари для связи
    QMap<int, ShapeItem*> m_idToShape;
    QMap<ConnectionItem*, int> m_connToId;
};

#endif
