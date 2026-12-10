#include "mainwindow.h"
#include "graphics.h"
#include "database.h"
#include "shapecountdelegate.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QSplitter>
#include <QMessageBox>
#include <QHeaderView>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    // Инициализируем базу данных
    if (!DatabaseManager::instance().initialize()) {
        QMessageBox::critical(this, "Ошибка", "Не удалось инициализировать базу данных");
        return;
    }
    setupUI();// настраиваем интерфейс
    refreshModel(); // Загружаем данные в таблицу
}

MainWindow::~MainWindow() {}
// Настройка пользовательского интерфейса
void MainWindow::setupUI() {
    auto* central = new QWidget(this);
    auto* mainLayout = new QVBoxLayout(central);

    // Панель управления фигурами
    auto* controlPanel = new QGroupBox("Создание фигур", this);
    auto* controlLayout = new QHBoxLayout(controlPanel);

    controlLayout->addWidget(new QLabel("Ширина:"));
    m_widthSpin = new QSpinBox(this);
    m_widthSpin->setRange(20, 300);
    m_widthSpin->setValue(80);
    controlLayout->addWidget(m_widthSpin);

    controlLayout->addWidget(new QLabel("Высота:"));
    m_heightSpin = new QSpinBox(this);
    m_heightSpin->setRange(20, 300);
    m_heightSpin->setValue(60);
    controlLayout->addWidget(m_heightSpin);

    // Кнопки создания фигур
    auto* btnRect = new QPushButton("▭ Прямоугольник", this);
    auto* btnEllipse = new QPushButton("◯ Эллипс", this);
    auto* btnPolygon = new QPushButton("⬡ Многоугольник", this);
    controlLayout->addWidget(btnRect);
    controlLayout->addWidget(btnEllipse);
    controlLayout->addWidget(btnPolygon);

    // Кнопка режима соединения
    m_btnConnect = new QPushButton("🔗 Режим соединения", this);
    m_btnConnect->setCheckable(true);
    controlLayout->addWidget(m_btnConnect);

    // Кнопка удаления
    auto* btnDelete = new QPushButton("❌ Удалить выбранную", this);
    controlLayout->addWidget(btnDelete);

    controlLayout->addStretch();
    mainLayout->addWidget(controlPanel);

    // Панель фильтров
    auto* filterPanel = new QGroupBox("Фильтрация (без удаления из БД)", this);
    auto* filterLayout = new QHBoxLayout(filterPanel);

    filterLayout->addWidget(new QLabel("№ фигуры:"));
    m_filterId = new QSpinBox(this);
    m_filterId->setRange(0, 10000);
    m_filterId->setSpecialValueText("Любой");
    filterLayout->addWidget(m_filterId);

    filterLayout->addWidget(new QLabel("Тип:"));
    m_filterType = new QComboBox(this);
    m_filterType->addItem("Все", "");
    m_filterType->addItem("Прямоугольник", "rectangle");
    m_filterType->addItem("Эллипс", "ellipse");
    m_filterType->addItem("Многоугольник", "polygon");
    filterLayout->addWidget(m_filterType);

    filterLayout->addWidget(new QLabel("Мин. кол-во:"));
    m_filterCount = new QSpinBox(this);
    m_filterCount->setRange(0, 1000);
    m_filterCount->setValue(0);
    filterLayout->addWidget(m_filterCount);

    auto* btnApply = new QPushButton("Применить фильтр", this);
    auto* btnReset = new QPushButton("Сбросить", this);
    filterLayout->addWidget(btnApply);
    filterLayout->addWidget(btnReset);
    filterLayout->addStretch();

    mainLayout->addWidget(filterPanel);

    // Сцена и таблица
    m_scene = new QGraphicsScene(this);
    m_view = new QGraphicsView(m_scene, this);
    m_view->setRenderHint(QPainter::Antialiasing);

    m_table = new QTableView(this);
    m_model = DatabaseManager::instance().createModel(this);

    // Настраиваем заголовки столбцов
    m_model->setHeaderData(0, Qt::Horizontal, "ID");
    m_model->setHeaderData(1, Qt::Horizontal, "Тип");
    m_model->setHeaderData(2, Qt::Horizontal, "Ширина");
    m_model->setHeaderData(3, Qt::Horizontal, "Высота");
    m_model->setHeaderData(4, Qt::Horizontal, "X");
    m_model->setHeaderData(5, Qt::Horizontal, "Y");
    m_model->setHeaderData(6, Qt::Horizontal, "Кол-во типа");

    m_table->setModel(m_model);
    m_table->hideColumn(0);     // Скрываем технический столбец ID
    m_table->setItemDelegateForColumn(6, new ShapeCountDelegate(m_table));  // Применяем кастомный делегат для колонки
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);

    // Разделитель между сценой и таблицей
    auto* splitter = new QSplitter(Qt::Vertical, this);
    splitter->addWidget(m_view);
    splitter->addWidget(m_table);
    splitter->setStretchFactor(0, 2);
    splitter->setStretchFactor(1, 1);
    mainLayout->addWidget(splitter);

    setCentralWidget(central);
    resize(1100, 750);

    // Подключения сигналов
    connect(btnRect, &QPushButton::clicked, this, &MainWindow::addRectangle);
    connect(btnEllipse, &QPushButton::clicked, this, &MainWindow::addEllipse);
    connect(btnPolygon, &QPushButton::clicked, this, &MainWindow::addPolygon);
    connect(m_btnConnect, &QPushButton::toggled, this, &MainWindow::toggleConnectionMode);
    connect(btnDelete, &QPushButton::clicked, this, &MainWindow::deleteSelected);
    connect(btnApply, &QPushButton::clicked, this, &MainWindow::applyFilter);
    connect(btnReset, &QPushButton::clicked, this, &MainWindow::resetFilter);
}

// Создание фигуры на сцене и в БД
void MainWindow::createShape(ShapeItem* shape) {
    int id = DatabaseManager::instance().insertShape(
        shape->shapeType(), shape->width(), shape->height(),
        shape->pos().x(), shape->pos().y());

    if (id < 0) {
        delete shape;
        return;
    }
    // Сохраняем ID в объекте и в словаре
    shape->setDatabaseId(id);
    m_idToShape[id] = shape;
    m_scene->addItem(shape);    // Добавляем на сцену
    connect(shape, &ShapeItem::clicked, this, &MainWindow::onShapeClicked);
    refreshModel();    // Обновляем таблицу
}

void MainWindow::addRectangle() {
    auto* shape = new RectangleItem(m_widthSpin->value(), m_heightSpin->value());
    // Располагаем фигуры со смещением, чтобы не накладывались
    shape->setPos(50 + (m_idToShape.size() % 6) * 40, 50 + (m_idToShape.size() % 6) * 40);
    createShape(shape);
}

void MainWindow::addEllipse() {
    auto* shape = new EllipseItem(m_widthSpin->value(), m_heightSpin->value());
    shape->setPos(50 + (m_idToShape.size() % 6) * 40, 50 + (m_idToShape.size() % 6) * 40);
    createShape(shape);
}

void MainWindow::addPolygon() {
    auto* shape = new PolygonItem(m_widthSpin->value(), m_heightSpin->value());
    shape->setPos(50 + (m_idToShape.size() % 6) * 40, 50 + (m_idToShape.size() % 6) * 40);
    createShape(shape);
}

// Переключение режима соединения
void MainWindow::toggleConnectionMode() {
    m_connectionMode = m_btnConnect->isChecked();
    m_firstShape = nullptr;
    if (m_connectionMode) {
        m_btnConnect->setText("🔗 Режим соединения (ВКЛ — кликните 2 фигуры)");
        m_btnConnect->setStyleSheet("background-color: #aaffaa;");
    } else {
        m_btnConnect->setText("🔗 Режим соединения");
        m_btnConnect->setStyleSheet("");
    }
}

// Обработка клика по фигуре
void MainWindow::onShapeClicked(ShapeItem* shape) {
    if (!m_connectionMode) return;

    if (!m_firstShape) {
        m_firstShape = shape;
        shape->setSelected(true);
    } else if (m_firstShape != shape) {
        createConnection(m_firstShape, shape);
        m_firstShape->setSelected(false);
        m_firstShape = nullptr;
    }
}

// Создание связи между двумя фигурами
void MainWindow::createConnection(ShapeItem* src, ShapeItem* dst) {
    // Добавляем связь в БД
    int connId = DatabaseManager::instance().insertConnection(src->databaseId(), dst->databaseId());
    if (connId < 0) return;

    // Создаём линию на сцене
    auto* conn = new ConnectionItem(src, dst);
    conn->setDatabaseId(connId);
    m_scene->addItem(conn);
    src->addConnection(conn); // Регистрируем связь в обеих фигурах
    dst->addConnection(conn);
    m_connToId[conn] = connId;
}

// Применение фильтра
void MainWindow::applyFilter() {
    QStringList filters;

    int id = m_filterId->value();
    if (id > 0) {
        filters << QString("id = %1").arg(id);
    }

    QString type = m_filterType->currentData().toString();
    if (!type.isEmpty()) {
        filters << QString("type = '%1'").arg(type);
    }

    int minCount = m_filterCount->value();
    if (minCount > 0) {
        filters << QString("type_count >= %1").arg(minCount);
    }

    m_model->setFilter(filters.join(" AND "));
}

// Сброс фильтра
void MainWindow::resetFilter() {
    m_model->setFilter("");
    m_filterId->setValue(0);
    m_filterType->setCurrentIndex(0);
    m_filterCount->setValue(0);
}

//удаление выбранной фигуры
void MainWindow::deleteSelected() {
    int row = m_table->currentIndex().row();
    if (row < 0) {
        QMessageBox::information(this, "Внимание", "Выберите строку в таблице");
        return;
    }

    int shapeId = m_model->index(row, 0).data().toInt();
    auto* shape = m_idToShape.value(shapeId, nullptr);
    if (!shape) {
        QMessageBox::warning(this, "Ошибка", "Фигура не найдена на сцене");
        return;
    }

    // Каскадное удаление связей со сцены
    const auto connections = shape->connections();
    for (auto* conn : connections) {
        removeConnectionFromScene(conn);
    }

    // Удаление из БД (внутри deleteShape связи в БД тоже удалятся)
    DatabaseManager::instance().deleteShape(shapeId);

    // Удаление со сцены
    m_scene->removeItem(shape);
    m_idToShape.remove(shapeId);
    delete shape;

    refreshModel();
}

// Удаление связи со сцен
void MainWindow::removeConnectionFromScene(ConnectionItem* conn) {
    if (conn->source()) conn->source()->removeConnection(conn);
    if (conn->dest()) conn->dest()->removeConnection(conn);
    m_scene->removeItem(conn);
    m_connToId.remove(conn);
    delete conn;
}

// Обновление модели
void MainWindow::refreshModel() {
    m_model->select();
}
