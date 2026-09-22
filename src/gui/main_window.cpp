#include "gui/main_window.h"

#include "config.h"

#include <QColorDialog>
#include <QHBoxLayout>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("DraftLens");
    resize(config_gui::kDefaultWindowWidth, config_gui::kDefaultWindowHeight);

    setupCentralWidget();
    setupToolBar();
}

void MainWindow::setupCentralWidget() {
    m_canvas = new PaintCanvas(this);

    m_canvas->setFixedSize(config_gui::kInitialCanvasWidth, config_gui::kInitialCanvasHeight);

    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidget(m_canvas);
    m_scrollArea->setAlignment(Qt::AlignCenter);
    m_scrollArea->setWidgetResizable(false);

    setCentralWidget(m_scrollArea);
}

void MainWindow::setupToolBar() {
    m_toolBar = addToolBar("Панель инструментов");
    m_toolBar->setMovable(false);

    m_toolBar->addWidget(new QLabel(" Толщина: ", this));
    m_penWidthSpinBox = new QSpinBox(this);
    m_penWidthSpinBox->setRange(config_gui::kMinPenWidth, config_gui::kMaxPenWidth);
    m_penWidthSpinBox->setValue(config_gui::kDefaultPenWidth);
    m_toolBar->addWidget(m_penWidthSpinBox);

    connect(m_penWidthSpinBox, &QSpinBox::valueChanged, m_canvas, &PaintCanvas::setPenWidth);

    m_toolBar->addSeparator();

    m_colorButton = new QPushButton("Цвет", this);
    m_toolBar->addWidget(m_colorButton);

    connect(m_colorButton, &QPushButton::clicked, this, [this]() {
        const QColor newColor = QColorDialog::getColor(m_canvas->getPenColor(), this, "Выберите цвет кисти");
        if (newColor.isValid()) {
            m_canvas->setPenColor(newColor);
        }
    });

    m_toolBar->addSeparator();

    m_clearButton = new QPushButton("Очистить", this);
    m_toolBar->addWidget(m_clearButton);
    connect(m_clearButton, &QPushButton::clicked, m_canvas, &PaintCanvas::clearCanvas);
}