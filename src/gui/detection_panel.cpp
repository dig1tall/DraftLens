#include "gui/detection_panel.h"
#include "config.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QFontMetrics>

class QVBoxLayout;

DetectionPanelHeader::DetectionPanelHeader(QWidget *parent) : QWidget(parent) {
    setCursor(Qt::PointingHandCursor);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
}

void DetectionPanelHeader::setCollapsed(bool collapsed) {
    m_isCollapsed = collapsed;
    update();
}

void DetectionPanelHeader::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        emit toggled();
    }
    QWidget::mousePressEvent(event);
}

void DetectionPanelHeader::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Рисуем фон шапки в тон палитре
    painter.fillRect(rect(), palette().window());
    painter.setPen(palette().color(QPalette::WindowText));

    if (m_isCollapsed) {
        // 1. Рисуем стрелочку «вправо» (▶) сверху по центру узкой полоски
        const int cx = width() / 2;
        QPolygon arrow;
        arrow << QPoint(cx - 4, 15) << QPoint(cx + 4, 15) << QPoint(cx, 22);
        painter.setBrush(palette().color(QPalette::WindowText));
        painter.drawPolygon(arrow);

        // 2. Рисуем текст вертикально по центру всей доступной высоты панели
        painter.save();
        painter.translate(width() / 2 + 5, height() / 2); // Центр по вертикали и горизонтали
        painter.rotate(-90); // Поворот текста снизу вверх

        QFont font = painter.font();
        font.setBold(true);
        painter.setFont(font);

        const QString text = "Analysis & Detectors";
        const QFontMetrics fm(font);
        const int textWidth = fm.horizontalAdvance(text);

        // Центрируем текст относительно центра вращения
        painter.drawText(-textWidth / 2, 0, text);
        painter.restore();
    } else {
        // В развернутом состоянии: горизонтальный заголовок
        QFont font = painter.font();
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(12, 22, "Analysis & Detectors");

        // Стрелочка влево (◀) справа в шапке
        int cx = width() - 24;
        QPolygon arrow;
        arrow << QPoint(cx + 6, 14) << QPoint(cx, 18) << QPoint(cx + 6, 22);
        painter.setBrush(palette().color(QPalette::WindowText));
        painter.drawPolygon(arrow);
    }
}



DetectionPanel::DetectionPanel(QWidget *parent) : QDockWidget(parent) {
    // Убираем стандартные рамки и заголовки QDockWidget
    setFeatures(QDockWidget::NoDockWidgetFeatures);
    setAllowedAreas(Qt::RightDockWidgetArea);

    // Устанавливаем ограничения ширины, чтобы не ломать верстку
    setMinimumWidth(config_gui::kDetectionPanelMinWidth);
    setMaximumWidth(config_gui::kDetectionPanelMaxWidth);

    // Полностью отключаем дефолтный заголовок док-виджета
    setTitleBarWidget(new QWidget(this));

    setupUI();
}

void DetectionPanel::setupUI() {
    QWidget* mainContainer = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(mainContainer);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // 1. Кастомная шапка (в развернутом виде имеет фиксированную высоту, в свернутом растягивается на всю высоту)
    m_headerWidget = new DetectionPanelHeader(this);
    m_headerWidget->setFixedHeight(config_gui::kDetectionHeaderHeight); // Высота шапки в открытом состоянии
    mainLayout->addWidget(m_headerWidget);

    // 2. Внутренний контейнер со всем содержимым панели
    m_contentContainer = new QWidget(this);
    QVBoxLayout* contentLayout = new QVBoxLayout(m_contentContainer);
    contentLayout->setContentsMargins(6, 6, 6, 6);

    // Кнопка создания детектора
    m_btnAdd = new QPushButton("+ Add detector", this);
    contentLayout->addWidget(m_btnAdd);

    // Блок 2: Список работающих детекторов
    contentLayout->addWidget(new QLabel("Active detectors:", this));
    m_detectorListWidget = new QListWidget(this);
    m_detectorListWidget->setMaximumHeight(config_gui::kActiveDetectorsMaxHeight);
    contentLayout->addWidget(m_detectorListWidget);

    // Блок 3: Список найденных объектов (OBJ)
    contentLayout->addWidget(new QLabel("Found objects:", this));
    m_objectListWidget = new QListWidget(this);
    contentLayout->addWidget(m_objectListWidget);

    m_contentContainer->setLayout(contentLayout);
    mainLayout->addWidget(m_contentContainer);

    mainContainer->setLayout(mainLayout);
    setWidget(mainContainer);

    // Связи
    connect(m_headerWidget, &DetectionPanelHeader::toggled, this, &DetectionPanel::toggleCollapse);
    connect(m_btnAdd, &QPushButton::clicked, this, &DetectionPanel::onCreateClicked);
}

void DetectionPanel::toggleCollapse() {
    m_isCollapsed = !m_isCollapsed;
    m_headerWidget->setCollapsed(m_isCollapsed);

    if (m_isCollapsed) {
        m_contentContainer->hide();     // Скрываем начинку
        m_headerWidget->setFixedHeight(QWIDGETSIZE_MAX); // Позволяем шапке растянуться на всю высоту панели

        // Сужаем до узкой полоски
        setMinimumWidth(config_gui::kDetectionPanelCollapsedWidth);
        setFixedWidth(config_gui::kDetectionPanelCollapsedWidth);
    } else {
        // Возвращаем ограничения для нормального отображения
        setMinimumWidth(config_gui::kDetectionPanelMinWidth);
        setFixedWidth(QWIDGETSIZE_MAX);

        m_headerWidget->setFixedHeight(config_gui::kDetectionHeaderHeight); // Возвращаем нормальную высоту шапки
        m_contentContainer->show();     // Показываем начинку обратно
    }
}

void DetectionPanel::onCreateClicked() {
    emit createDetectorRequested();
}

void DetectionPanel::onDeleteClicked() {
    // Логика удаления
}