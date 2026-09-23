#include "gui/main_window.h"

#include "config.h"

#include <QColorDialog>
#include <QLabel>
#include <QSlider>
#include <QHBoxLayout>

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

QWidget* MainWindow::createPenWidthWidget() {
    QWidget* penWidthContainer = new QWidget(this);
    QHBoxLayout* penWidthLayout = new QHBoxLayout(penWidthContainer);
    penWidthContainer->setFixedWidth(260);
    penWidthLayout->setContentsMargins(10, 0, 10, 0);
    penWidthLayout->setSpacing(4);

    penWidthLayout->addWidget(new QLabel("Width: ", this));

    QPushButton* minusButton = new QPushButton("-", this);
    minusButton->setFixedWidth(26);
    penWidthLayout->addWidget(minusButton);

    QSlider* penWidthSlider = new QSlider(Qt::Horizontal, this);
    penWidthSlider->setRange(config_gui::kMinPenWidth, config_gui::kMaxPenWidth);
    penWidthSlider->setValue(config_gui::kDefaultPenWidth);
    penWidthSlider->setFixedWidth(100);
    penWidthLayout->addWidget(penWidthSlider);

    QPushButton* plusButton = new QPushButton("+", this);
    plusButton->setFixedWidth(26);
    penWidthLayout->addWidget(plusButton);

    QLabel* widthValueLabel = new QLabel(QString::number(config_gui::kDefaultPenWidth) + " px", this);
    widthValueLabel->setFixedWidth(35);
    penWidthLayout->addWidget(widthValueLabel);

    connect(penWidthSlider, &QSlider::valueChanged, this, [this, widthValueLabel](int value) {
        m_canvas->setPenWidth(value);
        widthValueLabel->setText(QString::number(value) + " px");
    });

    connect(minusButton, &QPushButton::clicked, this, [penWidthSlider]() {
        penWidthSlider->setValue(penWidthSlider->value() - 1);
    });

    connect(plusButton, &QPushButton::clicked, this, [penWidthSlider]() {
        penWidthSlider->setValue(penWidthSlider->value() + 1);
    });

    return penWidthContainer;
}

QWidget* MainWindow::createPenButton() {
    QPushButton* penBtn = new QPushButton("Pen", this);
    penBtn->setFixedWidth(55);

    connect(penBtn, &QPushButton::clicked, this, [this]() {
        m_canvas->setTool(PaintCanvas::Tool::Pen);
    });

    return penBtn;
}

QWidget* MainWindow::createEraserButton(const std::function<void(const QColor&)>& updateIndicator) {
    QPushButton* eraserBtn = new QPushButton("Eraser", this);
    eraserBtn->setFixedWidth(65);

    connect(eraserBtn, &QPushButton::clicked, this, [this, updateIndicator]() {
        m_canvas->setPenColor(Qt::white);
        updateIndicator(Qt::white);
    });

    return eraserBtn;
}

QWidget* MainWindow::createFillButton() {
    QPushButton* fillBtn = new QPushButton("Fill", this);
    fillBtn->setFixedWidth(55);

    connect(fillBtn, &QPushButton::clicked, this, [this]() {
        m_canvas->setTool(PaintCanvas::Tool::Fill);
    });

    return fillBtn;
}

QWidget* MainWindow::createPaletteWidget(const std::function<void(const QColor&)>& updateIndicator) {
    const QList<QColor> colors = {
        Qt::black, Qt::darkGray, Qt::red, Qt::green,
        Qt::blue, Qt::yellow, Qt::magenta, Qt::cyan, Qt::white
    };

    QWidget* paletteContainer = new QWidget(this);
    QHBoxLayout* paletteLayout = new QHBoxLayout(paletteContainer);
    paletteLayout->setContentsMargins(0, 0, 0, 0);
    paletteLayout->setSpacing(5);

    for (const QColor& color : colors) {
        QPushButton* colorBtn = new QPushButton(this);
        colorBtn->setFixedSize(20, 20);

        colorBtn->setStyleSheet(QString(
            "QPushButton { background-color: %1; border: 2px solid #1d1b1b; border-radius: 3px; }"
            "QPushButton:hover { border: 2px solid #ffffff; }"
        ).arg(color.name()));

        connect(colorBtn, &QPushButton::clicked, this, [this, color, updateIndicator]() {
            m_canvas->setPenColor(color);
            updateIndicator(color);
        });

        paletteLayout->addWidget(colorBtn);
    }

    return paletteContainer;
}

QWidget* MainWindow::createCustomColorButton(const std::function<void(const QColor&)>& updateIndicator) {
    QPushButton* customColorBtn = new QPushButton("Palette...", this);
    customColorBtn->setFixedWidth(90);

    connect(customColorBtn, &QPushButton::clicked, this, [this, updateIndicator]() {
        const QColor newColor = QColorDialog::getColor(m_canvas->getPenColor(), this, "Select a brush color");
        if (newColor.isValid()) {
            m_canvas->setPenColor(newColor);
            updateIndicator(newColor);
        }
    });

    return customColorBtn;
}

QWidget* MainWindow::createClearButton() {
    QPushButton* clearButton = new QPushButton("Clear", this);
    connect(clearButton, &QPushButton::clicked, m_canvas, &PaintCanvas::clearCanvas);
    return clearButton;
}



void MainWindow::setupToolBar() {
    m_toolBar = addToolBar("Toolbar");
    m_toolBar->setMovable(false);

    // Width
    m_toolBar->addWidget(createPenWidthWidget());
    m_toolBar->addSeparator();

    // Color
    m_toolBar->addWidget(new QLabel("Color: ", this));

    QLabel* currentColorIndicator = new QLabel(this);
    currentColorIndicator->setFixedSize(20, 20);

    auto updateIndicator = [currentColorIndicator](const QColor& color) {
        currentColorIndicator->setStyleSheet(QString(
            "border: 2px solid #ffffff; border-radius: 3px; background-color: %1;"
        ).arg(color.name()));
    };

    updateIndicator(config_gui::kDefaultPenColor);
    m_toolBar->addWidget(currentColorIndicator);

    m_toolBar->addWidget(createPenButton());               // <--- Кнопка Pen
    // Eraser
    m_toolBar->addWidget(createEraserButton(updateIndicator));
    m_toolBar->addWidget(createFillButton());
    m_toolBar->addSeparator();

    // Clear
    m_toolBar->addWidget(createClearButton());
    m_toolBar->addSeparator();

    // Palette
    m_toolBar->addWidget(createPaletteWidget(updateIndicator));
    m_toolBar->addWidget(createCustomColorButton(updateIndicator));
    m_toolBar->addSeparator();


}