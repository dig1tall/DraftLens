#include "gui/main_window.h"
#include "gui/detector_config_dialog.h"
#include "core/detection_worker.h"
#include "config.h"

#include <QColorDialog>
#include <QLabel>
#include <QSlider>
#include <QShortcut>
#include <QKeySequence>
#include <QMessageBox>
#include <QFileDialog>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QStatusBar>
#include <QSpinBox>
#include <QFormLayout>
#include <QThread>
#include <QDialog>
#include <QVBoxLayout>
#include <QTextBrowser>
#include <QPushButton>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("DraftLens");
    resize(config_gui::kDefaultWindowWidth, config_gui::kDefaultWindowHeight);
    setMinimumSize(config_gui::kMinWindowWidth, config_gui::kMinWindowHeight);
    setupCentralWidget();
    setupToolBar();
    setupMenuBar();
    setupStatusBar();
    setupDetectionPanel();
    setupShortcuts();
}

MainWindow::~MainWindow() {
    for (auto& info : m_activeDetectors) {
        if (info.thread) {
            info.thread->quit();
            info.thread->wait();
        }
    }
}

void MainWindow::setupCentralWidget() {
    m_canvas = new PaintCanvas(this);

    m_canvas->setFixedSize(config_gui::kInitialCanvasWidth, config_gui::kInitialCanvasHeight);

    connect(m_canvas, &PaintCanvas::detectionRequested, this, &MainWindow::runDetection);

    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidget(m_canvas);
    m_scrollArea->setAlignment(Qt::AlignCenter);
    m_scrollArea->setWidgetResizable(false);

    setCentralWidget(m_scrollArea);
}

void MainWindow::setupToolBar() {
    m_toolBar = addToolBar("Toolbar");
    m_toolBar->setMovable(false);

    // Undo / Redo
    m_toolBar->addWidget(createUndoRedoWidget());
    m_toolBar->addSeparator();

    // Pen width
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

    // Tool buttons group
    m_toolGroup = new QButtonGroup(this);
    m_toolGroup->setExclusive(true);

    QWidget* penWidget = createPenButton();
    QWidget* eraserWidget = createEraserButton();
    QWidget* fillWidget = createFillButton();
    QWidget* eyedropperWidget = createEyedropperButton(updateIndicator);

    m_toolGroup->addButton(m_penBtn);
    m_toolGroup->addButton(m_eraserBtn);
    m_toolGroup->addButton(m_fillBtn);
    m_toolGroup->addButton(m_eyedropperBtn);

    m_toolBar->addWidget(penWidget);
    m_toolBar->addWidget(eraserWidget);
    m_toolBar->addWidget(fillWidget);
    m_toolBar->addWidget(eyedropperWidget);
    m_toolBar->addSeparator();

    // Clear
    m_toolBar->addWidget(createClearButton());
    m_toolBar->addSeparator();

    // Palette
    m_toolBar->addWidget(createPaletteWidget(updateIndicator));
    m_toolBar->addWidget(createCustomColorButton(updateIndicator));
    m_toolBar->addSeparator();

    // Sync active tool button state with canvas
    connect(m_canvas, &PaintCanvas::toolChanged, this, [this](PaintCanvas::Tool tool) {
        switch (tool) {
            case PaintCanvas::Tool::Pen:
                m_penBtn->setChecked(true);
                break;
            case PaintCanvas::Tool::Eraser:
                m_eraserBtn->setChecked(true);
                break;
            case PaintCanvas::Tool::Fill:
                m_fillBtn->setChecked(true);
                break;
            case PaintCanvas::Tool::Eyedropper:
                m_eyedropperBtn->setChecked(true);
                break;
        }
    });
}


void MainWindow::setupMenuBar() {
    QMenuBar* bar = menuBar();

    // File
    QMenu* fileMenu = bar->addMenu("&File");

    QAction* newAct = fileMenu->addAction("&New Image");
    newAct->setShortcut(QKeySequence::New); // Ctrl+N
    connect(newAct, &QAction::triggered, this, &MainWindow::newImage);

    QAction* openAct = fileMenu->addAction("&Open...");
    openAct->setShortcut(QKeySequence::Open); // Ctrl+O
    connect(openAct, &QAction::triggered, this, &MainWindow::openFile);

    fileMenu->addSeparator();

    QAction* saveAct = fileMenu->addAction("&Save");
    saveAct->setShortcut(QKeySequence::Save); // Ctrl+S
    connect(saveAct, &QAction::triggered, this, &MainWindow::saveFile);

    QAction* saveAsAct = fileMenu->addAction("Save &As...");
    saveAsAct->setShortcut(QKeySequence::SaveAs); // Ctrl+Shift+S
    connect(saveAsAct, &QAction::triggered, this, &MainWindow::saveFileAs);

    fileMenu->addSeparator();

    QAction* exitAct = fileMenu->addAction("E&xit");
    exitAct->setShortcut(QKeySequence::Quit); // Ctrl+Q / Alt+F4
    connect(exitAct, &QAction::triggered, this, &QWidget::close);

    // Image
    QMenu* imageMenu = bar->addMenu("&Image");

    QAction* resizeAct = imageMenu->addAction("&Canvas Size...");
    connect(resizeAct, &QAction::triggered, this, &MainWindow::resizeCanvasDialog);

    // Help
    QMenu* helpMenu = bar->addMenu("&Help");

    QAction* aboutAct = helpMenu->addAction("&About DraftLens");
    connect(aboutAct, &QAction::triggered, this, &MainWindow::showAboutDialog);
}

void MainWindow::setupStatusBar() {
    // Canvas size label
    m_statusPosLabel = new QLabel("X: 0, Y: 0 px", this);
    m_statusPosLabel->setMinimumWidth(120);

    // Canvas size label
    const QSize canvasSize = m_canvas->getImage().size();
    m_statusSizeLabel = new QLabel(
        QString("Canvas: %1x%2 px").arg(canvasSize.width()).arg(canvasSize.height()),
        this
    );

    statusBar()->addPermanentWidget(m_statusPosLabel);
    statusBar()->addPermanentWidget(m_statusSizeLabel);

    // Update cursor position on mouse move
    connect(m_canvas, &PaintCanvas::mouseMoved, this, [this](const QPoint& pos) {
        m_statusPosLabel->setText(QString("X: %1, Y: %2 px").arg(pos.x()).arg(pos.y()));
    });

    // Update canvas size on resize
    connect(m_canvas, &PaintCanvas::canvasResized, this, [this](const QSize& newSize) {
        m_statusSizeLabel->setText(QString("Canvas: %1x%2 px").arg(newSize.width()).arg(newSize.height()));
    });
}

void MainWindow::setupDetectionPanel() {
    m_detectionPanel = new DetectionPanel(this);
    addDockWidget(Qt::RightDockWidgetArea, m_detectionPanel);

    // Handle detector creation requested from the panel
    connect(m_detectionPanel, &DetectionPanel::createDetectorRequested, this, [this]() {
        DetectorConfigDialog dialog(this);
        if (dialog.exec() == QDialog::Accepted) {
            DetectionWorker::DetectorType selectedType = dialog.getSelectedDetectorType();

            // Generate unique name and ID
            int currentId = m_nextDetectorId++;
            QString detectorName = QString("Geometry Detector #%1").arg(currentId);

            // Create worker thread and detector worker
            QThread *thread = new QThread(this);
            DetectionWorker *worker = new DetectionWorker(selectedType);
            worker->moveToThread(thread);

            // Clean up worker and thread automatically after thread finishes
            connect(thread, &QThread::finished, worker, &QObject::deleteLater);
            connect(thread, &QThread::finished, thread, &QObject::deleteLater);

            connect(worker, &DetectionWorker::DetectFinish, this,
                [this, detectorName](const std::vector<DetectedObject>& objects) {
                        m_detectionPanel->updateDetectorObjects(detectorName, objects);
                    }, Qt::QueuedConnection);

            thread->start();

            // Store active detector metadata
            m_activeDetectors.append({detectorName, thread, worker});

            m_detectionPanel->addDetectorItem(detectorName);

            runDetection();
        }
    });

    // Handle detector removal requested from the panel
    connect(m_detectionPanel, &DetectionPanel::deleteDetectorRequested, this, [this](const QString &detectorName) {
        // Find matching detector in the active list by name
        auto it = std::find_if(m_activeDetectors.begin(), m_activeDetectors.end(),
            [&detectorName](const ActiveDetectorInfo &info) {
                return info.name == detectorName;
            });

        if (it == m_activeDetectors.end())
            return;

        // Stop worker thread
        if (it->thread) {
            it->thread->quit();
            it->thread->wait();
        }

        // Remove detector entry from active list
        int index = std::distance(m_activeDetectors.begin(), it);
        m_activeDetectors.erase(it);

        // Remove detector item and its results from the panel
        m_detectionPanel->removeDetectorItem(detectorName);
    });
}

void MainWindow::setupShortcuts() {
    // Ctrl+Z
    QShortcut* undoShortcut = new QShortcut(QKeySequence::Undo, this);
    undoShortcut->setContext(Qt::ApplicationShortcut);
    connect(undoShortcut, &QShortcut::activated, m_canvas, &PaintCanvas::undo);

    // Ctrl+Y / Ctrl+Shift+Z
    QShortcut* redoShortcut = new QShortcut(QKeySequence::Redo, this);
    redoShortcut->setContext(Qt::ApplicationShortcut);
    connect(redoShortcut, &QShortcut::activated, m_canvas, &PaintCanvas::redo);
}

QWidget* MainWindow::createUndoRedoWidget() {
    QWidget* container = new QWidget(this);
    QHBoxLayout* layout = new QHBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);

    QPushButton* undoBtn = new QPushButton("Undo", this);
    undoBtn->setFixedWidth(50);
    connect(undoBtn, &QPushButton::clicked, m_canvas, &PaintCanvas::undo);

    QPushButton* redoBtn = new QPushButton("Redo", this);
    redoBtn->setFixedWidth(50);
    connect(redoBtn, &QPushButton::clicked, m_canvas, &PaintCanvas::redo);

    layout->addWidget(undoBtn);
    layout->addWidget(redoBtn);

    return container;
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
    m_penBtn = new QPushButton("Pen", this);
    m_penBtn->setFixedWidth(55);
    m_penBtn->setCheckable(true);
    m_penBtn->setChecked(true);

    connect(m_penBtn, &QPushButton::clicked, this, [this]() {
        m_canvas->setTool(PaintCanvas::Tool::Pen);
    });

    return m_penBtn;
}

QWidget* MainWindow::createEraserButton() {
    m_eraserBtn = new QPushButton("Eraser", this);
    m_eraserBtn->setFixedWidth(65);
    m_eraserBtn->setCheckable(true);

    connect(m_eraserBtn, &QPushButton::clicked, this, [this]() {
        m_canvas->setTool(PaintCanvas::Tool::Eraser);
    });

    return m_eraserBtn;
}

QWidget* MainWindow::createFillButton() {
    m_fillBtn = new QPushButton("Fill", this);
    m_fillBtn->setFixedWidth(55);
    m_fillBtn->setCheckable(true);

    connect(m_fillBtn, &QPushButton::clicked, this, [this]() {
        m_canvas->setTool(PaintCanvas::Tool::Fill);
    });

    return m_fillBtn;
}

QWidget* MainWindow::createEyedropperButton(const std::function<void(const QColor&)>& updateIndicator) {
    m_eyedropperBtn = new QPushButton("Picker", this);
    m_eyedropperBtn->setFixedWidth(60);
    m_eyedropperBtn->setCheckable(true);

    connect(m_eyedropperBtn, &QPushButton::clicked, this, [this]() {
        m_canvas->setTool(PaintCanvas::Tool::Eyedropper);
    });

    // Update the current color indicator
    connect(m_canvas, &PaintCanvas::colorPicked, this, [updateIndicator](const QColor& color) {
        updateIndicator(color);
    });

    return m_eyedropperBtn;
}

QWidget* MainWindow::createClearButton() {
    QPushButton* clearButton = new QPushButton("Clear", this);
    connect(clearButton, &QPushButton::clicked, m_canvas, &PaintCanvas::clearCanvas);
    return clearButton;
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
            if (m_canvas->getTool() == PaintCanvas::Tool::Eraser || m_canvas->getTool() == PaintCanvas::Tool::Eyedropper)
                m_canvas->setTool(PaintCanvas::Tool::Pen);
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
            if (m_canvas->getTool() == PaintCanvas::Tool::Eraser || m_canvas->getTool() == PaintCanvas::Tool::Eyedropper)
                m_canvas->setTool(PaintCanvas::Tool::Pen);
            updateIndicator(newColor);
        }
    });

    return customColorBtn;
}

void MainWindow::newImage() {
    const QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Save Changes?",
        "Do you want to save the current image before creating a new one?",
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel
    );

    if (reply == QMessageBox::Cancel) {
        return;
    }

    if (reply == QMessageBox::Save) {
        if (!saveFile()) {
            return;
        }
    }

    m_canvas->clearCanvas();
    m_currentFilePath.clear();
    setWindowTitle("DraftLens - Untitled");
}

void MainWindow::openFile() {
    const QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Save Changes?",
        "Do you want to save the current image before opening another one?",
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel
    );

    if (reply == QMessageBox::Cancel) {
        return;
    }

    if (reply == QMessageBox::Save) {
        if (!saveFile()) {
            return;
        }
    }

    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Open Image",
        "",
        "Images (*.png *.jpg *.jpeg *.bmp);;All Files (*)"
    );

    if (!fileName.isEmpty()) {
        if (m_canvas->loadImage(fileName)) {
            m_currentFilePath = fileName;
            setWindowTitle(QString("DraftLens - %1").arg(fileName));
        } else {
            QMessageBox::warning(this, "Error", "Failed to load image!");
        }
    }
}

bool MainWindow::saveFile() {
    if (m_currentFilePath.isEmpty()) {
        return saveFileAs();
    }

    if (m_canvas->saveImage(m_currentFilePath)) {
        return true;
    }

    QMessageBox::warning(this, "Error", "Failed to save image!");
    return false;
}

bool MainWindow::saveFileAs() {
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Save Image As",
        "untitled.png",
        "PNG Image (*.png);;JPEG Image (*.jpg *.jpeg);;Bitmap (*.bmp)"
    );

    if (fileName.isEmpty()) {
        return false;
    }

    if (m_canvas->saveImage(fileName)) {
        m_currentFilePath = fileName;
        setWindowTitle(QString("DraftLens - %1").arg(fileName));
        return true;
    }

    QMessageBox::warning(this, "Error", "Failed to save image!");
    return false;
}

void MainWindow::resizeCanvasDialog() {
    const QSize currentSize = m_canvas->getImage().size();

    QDialog dialog(this);
    dialog.setWindowTitle("Canvas Size");

    auto* layout = new QVBoxLayout(&dialog);
    auto* formLayout = new QFormLayout();

    auto* widthSpin = new QSpinBox(&dialog);
    widthSpin->setRange(10, 10000);
    widthSpin->setValue(currentSize.width());
    widthSpin->setSuffix(" px");

    auto* heightSpin = new QSpinBox(&dialog);
    heightSpin->setRange(10, 10000);
    heightSpin->setValue(currentSize.height());
    heightSpin->setSuffix(" px");

    formLayout->addRow("Width:", widthSpin);
    formLayout->addRow("Height:", heightSpin);

    auto* buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
        &dialog
    );

    connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    layout->addLayout(formLayout);
    layout->addWidget(buttonBox);

    if (dialog.exec() == QDialog::Accepted) {
        m_canvas->resizeCanvas(widthSpin->value(), heightSpin->value());
    }
}

void MainWindow::showAboutDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("About DraftLens");
    dialog.setMinimumSize(500, 420);
    dialog.resize(540, 460);

    auto* mainLayout = new QVBoxLayout(&dialog);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(12);

    auto* titleLabel = new QLabel("DraftLens V1.0", &dialog);
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold;");

    auto* subtitleLabel = new QLabel(
        "Raster Graphics Editor & Real-Time Geometric Shape Detection Tool",
        &dialog
    );
    subtitleLabel->setStyleSheet("color: #a0a0a0; font-size: 12px;");

    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(subtitleLabel);

    auto* infoBrowser = new QTextBrowser(&dialog);
    infoBrowser->setOpenExternalLinks(true);
    infoBrowser->setFrameShape(QFrame::StyledPanel);
    infoBrowser->setHtml(
        "<style>"
        "  body { font-family: 'Segoe UI', sans-serif; font-size: 13px; line-height: 1.45; }"
        "  h3 { margin-top: 12px; margin-bottom: 4px; font-size: 14px; }"
        "  ul { margin-top: 4px; margin-bottom: 8px; padding-left: 18px; }"
        "  li { margin-bottom: 3px; }"
        "  code { font-family: Consolas, monospace; }"
        "</style>"

        "<p><b>DraftLens</b> is a desktop raster graphics editor combined with a multithreaded "
        "computer vision module for real-time recognition and classification of hand-drawn "
        "geometric shapes.</p>"

        "<h3>Drawing &amp; Canvas Tools</h3>"
        "<ul>"
        "  <li><b>Pen &amp; Eraser:</b> freehand drawing and erasing with adjustable brush width (1–50 px).</li>"
        "  <li><b>Fill &amp; Picker:</b> flood fill tool and color eyedropper sampling directly from the canvas.</li>"
        "  <li><b>Color Management:</b> quick preset color swatches and full system color palette dialog.</li>"
        "  <li><b>Action History:</b> multi-step <code>Undo</code> / <code>Redo</code> stack and instant canvas clearing.</li>"
        "  <li><b>File &amp; Canvas Operations:</b> creating, opening, and saving images (<code>PNG</code>, <code>JPG</code>, <code>BMP</code>) and dynamic canvas resizing.</li>"
        "</ul>"

        "<h3>Computer Vision &amp; Shape Detection</h3>"
        "<ul>"
        "  <li><b>Real-Time Processing:</b> asynchronous background worker threads (<code>DetectionWorker</code>) analyze canvas updates without blocking the UI.</li>"
        "  <li><b>Extensible Architecture:</b> modular detector pipeline based on <code>IShapeDetector</code> and <code>GeometryShapeDetector</code>.</li>"
        "  <li><b>Multi-Detector Management:</b> add, manage, and remove multiple detector instances on the fly.</li>"
        "  <li><b>Structured Results:</b> hierarchical tree view (<code>Found objects</code>) grouping detected contours and classified geometric primitives.</li>"
        "</ul>"

        "<h3>Technology Stack</h3>"
        "<ul>"
        "  <li><b>Language:</b> C++17 / C++20</li>"
        "  <li><b>GUI &amp; Multithreading:</b> Qt 6 (Widgets, QThread, Signals &amp; Slots)</li>"
        "  <li><b>Computer Vision:</b> OpenCV 4.14 (contour extraction, polygon approximation, shape classification)</li>"
        "  <li><b>Build System:</b> CMake</li>"
        "</ul>"

        "<h3>Project Information</h3>"
        "<p>Developed as a coursework project by <b>Matvey Dovgash</b> (BSUIR, Group 551004).<br>"
        "Source code &amp; releases: <a href='https://github.com/dig1tall/DraftLens'>github.com/dig1tall/DraftLens</a></p>"
    );

    mainLayout->addWidget(infoBrowser);

    auto* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();

    auto* closeButton = new QPushButton("Close", &dialog);
    closeButton->setMinimumWidth(90);
    closeButton->setDefault(true);
    connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);

    buttonLayout->addWidget(closeButton);
    mainLayout->addLayout(buttonLayout);

    dialog.exec();
}

void MainWindow::runDetection() {
    if (m_activeDetectors.isEmpty()) {
        return;
    }

    QImage qImg = m_canvas->getImage();
    if (qImg.isNull()) {
        return;
    }

    QImage swapped = qImg.convertToFormat(QImage::Format_RGB32);
    cv::Mat mat(swapped.height(), swapped.width(), CV_8UC4,
                const_cast<uchar*>(swapped.bits()), swapped.bytesPerLine());

    cv::Mat matBgr;
    cv::cvtColor(mat, matBgr, cv::COLOR_BGRA2BGR);
    cv::Mat frameCopy = matBgr.clone();


    for (const auto &info : m_activeDetectors) {
        if (info.worker) {
            QMetaObject::invokeMethod(info.worker, "StartDetect", Qt::QueuedConnection,
                                       Q_ARG(cv::Mat, frameCopy));
        }
    }
}