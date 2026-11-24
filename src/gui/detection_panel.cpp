#include "gui/detection_panel.h"
#include "config.h"

#include <QFontMetrics>
#include <QLabel>
#include <QListWidget>
#include <QMainWindow>
#include <QPainter>
#include <QPushButton>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>
#include <algorithm>
#include <QMenu>
#include <QTreeWidgetItem>
#include "core/i_shape_detector.h"

namespace {
const QString kPanelTitle = QStringLiteral("Analysis & Detectors");
}

// ---------------------------------------------------------------- VerticalTextLabel

VerticalTextLabel::VerticalTextLabel(const QString &text, QWidget *parent)
    : QWidget(parent), m_text(text) {
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
}

QFont VerticalTextLabel::boldFont() const {
    QFont f = font();
    f.setBold(true);
    return f;
}

QSize VerticalTextLabel::sizeHint() const {
    const QFontMetrics fm(boldFont());
    return QSize(fm.height() + 4, fm.horizontalAdvance(m_text) + 4);
}

QSize VerticalTextLabel::minimumSizeHint() const {
    return sizeHint();
}

void VerticalTextLabel::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::TextAntialiasing);
    p.setFont(boldFont());
    p.setPen(palette().color(QPalette::WindowText));

    // Поворот на -90°: текст читается снизу вверх
    p.translate(0, height());
    p.rotate(-90);
    p.drawText(QRect(0, 0, height(), width()), Qt::AlignCenter, m_text);
}

// ---------------------------------------------------------------- DetectionPanel

DetectionPanel::DetectionPanel(QWidget *parent)
    : QDockWidget(parent),
      m_expandedWidth(config_gui::kDetectionPanelInitialWidth) {
    setFeatures(NoDockWidgetFeatures);
    setAllowedAreas(Qt::RightDockWidgetArea);
    setTitleBarWidget(new QWidget(this)); // скрываем стандартный заголовок

    setupUI();

    // Панель стартует развернутой
    applyWidthLimits(config_gui::kDetectionPanelMinWidth,
                     config_gui::kDetectionPanelMaxWidth);
}

DetectionPanel::~DetectionPanel() {
    delete m_tab.data(); // ярлычок живёт в главном окне и сам не удалится вместе с панелью
}

void DetectionPanel::addDetectorItem(const QString &name) {
    if (m_detectorListWidget) {
        m_detectorListWidget->addItem(name);
    }
}

void DetectionPanel::removeDetectorItem(const QString &name) {
    m_resultsByDetector.remove(name);
    rebuildObjectTree();

    if (!m_detectorListWidget)
        return;

    // Ищем элемент по точному совпадению текста
    QList<QListWidgetItem*> items = m_detectorListWidget->findItems(name, Qt::MatchExactly);
    for (QListWidgetItem *item : items) {
        int row = m_detectorListWidget->row(item);
        if (row >= 0) {
            delete m_detectorListWidget->takeItem(row);
        }
    }
}

void DetectionPanel::updateDetectorObjects(const QString& detectorName, const std::vector<DetectedObject>& objects) {
    if (!m_objectListWidget)
        return;

    m_resultsByDetector[detectorName] = objects;
    rebuildObjectTree();
}

void DetectionPanel::rebuildObjectTree() {
    if (!m_objectListWidget)
        return;

    QSet<QString> expandedKeys;
    for (int i = 0; i < m_objectListWidget->topLevelItemCount(); ++i) {
        QTreeWidgetItem* item = m_objectListWidget->topLevelItem(i);
        if (item->isExpanded()) {
            expandedKeys.insert(item->data(0, Qt::UserRole).toString());
        }
    }

    m_objectListWidget->clear();

    for (auto it = m_resultsByDetector.cbegin(); it != m_resultsByDetector.cend(); ++it) {
        const QString& detectorName = it.key();
        const std::vector<DetectedObject>& objects = it.value();

        for (const auto& obj : objects) {
            QString displayName = QString::fromStdString(obj.object_name);
            if (displayName.isEmpty()) {
                displayName = "Unnamed Object";
            }

            QString key = QString("%1|%2|%3|%4|%5|%6")
                .arg(detectorName)
                .arg(displayName)
                .arg(obj.bounding_box.x)
                .arg(obj.bounding_box.y)
                .arg(obj.bounding_box.width)
                .arg(obj.bounding_box.height);

            // 1. Создаем главный элемент строки (название фигуры)
            QTreeWidgetItem* shapeItem = new QTreeWidgetItem(m_objectListWidget);
            shapeItem->setText(0, displayName);
            shapeItem->setData(0, Qt::UserRole, key);

            // 2. Создаем дочерние элементы с деталями, которые спрятаны внутри ветки
            new QTreeWidgetItem(shapeItem, {QString("Detector: %1").arg(detectorName)});

            QString boxStr = QString("Box: X:%1 Y:%2 W:%3 H:%4")
                .arg(obj.bounding_box.x)
                .arg(obj.bounding_box.y)
                .arg(obj.bounding_box.width)
                .arg(obj.bounding_box.height);
            new QTreeWidgetItem(shapeItem, {boxStr});

            new QTreeWidgetItem(shapeItem, {QString("Points count: %1").arg(obj.points.size())});
        }
    }

    for (int i = 0; i < m_objectListWidget->topLevelItemCount(); ++i) {
        QTreeWidgetItem* item = m_objectListWidget->topLevelItem(i);
        if (expandedKeys.contains(item->data(0, Qt::UserRole).toString())) {
            item->setExpanded(true);
        }
    }
}

void DetectionPanel::setupUI() {
    m_rootWidget = new QWidget(this);
    auto *rootLayout = new QVBoxLayout(m_rootWidget);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    // ===== Развернутая страница =====
    m_expandedPage = new QWidget(m_rootWidget);
    auto *expLayout = new QVBoxLayout(m_expandedPage);
    expLayout->setContentsMargins(0, 0, 0, 0);
    expLayout->setSpacing(0);

    // Шапка: только заголовок по центру
    auto *title = new QLabel(kPanelTitle, m_expandedPage);
    QFont tf = title->font();
    tf.setBold(true);
    title->setFont(tf);
    title->setAlignment(Qt::AlignCenter);
    title->setFixedHeight(config_gui::kDetectionHeaderHeight);
    expLayout->addWidget(title);

    // Содержимое
    auto *content = new QWidget(m_expandedPage);
    auto *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(6, 6, 6, 6);

    m_btnAdd = new QPushButton(tr("+ Add detector"), content);
    contentLayout->addWidget(m_btnAdd);

    contentLayout->addWidget(new QLabel(tr("Active detectors:"), content));
    m_detectorListWidget = new QListWidget(content);
    m_detectorListWidget->setMaximumHeight(config_gui::kActiveDetectorsMaxHeight);
    contentLayout->addWidget(m_detectorListWidget);

    m_detectorListWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_detectorListWidget, &QListWidget::customContextMenuRequested,
            this, &DetectionPanel::onDetectorContextMenu);

    contentLayout->addWidget(new QLabel(tr("Found objects:"), content));

    // Меняем QListWidget на QTreeWidget
    m_objectListWidget = new QTreeWidget(content);
    m_objectListWidget->setHeaderHidden(true); // Скрываем шапку таблицы, чтобы выглядело как аккуратный список
    contentLayout->addWidget(m_objectListWidget, 1);

    // При клике на строку — элегантно разворачиваем/сворачиваем ветку с деталями
    connect(m_objectListWidget, &QTreeWidget::itemClicked, this, [](QTreeWidgetItem* item, int column) {
        if (!item) return;
        // Если это родительский элемент (название фигуры), переключаем его состояние (развернуто/свернуто)
        if (item->parent() == nullptr) {
            item->setExpanded(!item->isExpanded());
        }
    });

    expLayout->addWidget(content, 1);
    rootLayout->addWidget(m_expandedPage);

    // ===== Свернутая страница (тонкая полоска): только текст по центру =====
    m_collapsedPage = new QWidget(m_rootWidget);
    auto *colLayout = new QVBoxLayout(m_collapsedPage);
    colLayout->setContentsMargins(0, 0, 0, 0);
    colLayout->setSpacing(0);

    auto *vText = new VerticalTextLabel(kPanelTitle, m_collapsedPage);
    colLayout->addStretch(1);
    colLayout->addWidget(vText, 0, Qt::AlignHCenter);
    colLayout->addStretch(1);

    m_collapsedPage->hide();
    rootLayout->addWidget(m_collapsedPage);

    setWidget(m_rootWidget);

    connect(m_btnAdd, &QPushButton::clicked, this, &DetectionPanel::onCreateClicked);
}

// ---------------------------------------------------------------- Ярлычок

void DetectionPanel::ensureTab() {
    if (m_tab || !parentWidget())
        return;

    m_tab = new QToolButton(parentWidget());
    m_tab->setFixedSize(config_gui::kDetectionTabWidth,
                        config_gui::kDetectionTabHeight);
    m_tab->setCursor(Qt::PointingHandCursor);
    m_tab->setStyleSheet(
        "QToolButton {"
        "  background: palette(window);"
        "  border: 1px solid palette(mid);"
        "  border-right: none;"
        "  border-top-left-radius: 6px;"
        "  border-bottom-left-radius: 6px;"
        "  font-size: 9px;"
        "}"
        "QToolButton:hover { background: palette(midlight); }");
    m_tab->hide();

    connect(m_tab, &QToolButton::clicked, this, &DetectionPanel::toggleCollapse);
}

void DetectionPanel::updateTab() {
    if (!m_tab)
        return;

    // Стрелка: в развернутом виде ▶ (свернуть вправо), в свернутом ◀ (развернуть влево)
    m_tab->setText(m_isCollapsed ? QStringLiteral("\u25C0")
                                 : QStringLiteral("\u25B6"));
    m_tab->setToolTip(m_isCollapsed ? tr("Развернуть") : tr("Свернуть"));

    const bool show = isVisible();
    m_tab->setVisible(show);
    if (!show)
        return;

    // geometry() задана в координатах родителя (главного окна)
    const QRect g = geometry();
    m_tab->move(g.left() - m_tab->width(),
                g.center().y() - m_tab->height() / 2);
    m_tab->raise();
}

// ---------------------------------------------------------------- Размеры и состояние

void DetectionPanel::applyWidthLimits(int minW, int maxW) {
    setMinimumWidth(minW);
    setMaximumWidth(maxW);
    if (m_rootWidget) {
        m_rootWidget->setMinimumWidth(minW);
        m_rootWidget->setMaximumWidth(maxW);
    }
}

void DetectionPanel::applyDockWidth(int width) {
    // Отложенно, чтобы layout главного окна успел учесть новые min/max
    QTimer::singleShot(0, this, [this, width]() {
        if (auto *mw = qobject_cast<QMainWindow *>(parentWidget()))
            mw->resizeDocks({this}, {width}, Qt::Horizontal);
    });
}

void DetectionPanel::showEvent(QShowEvent *event) {
    QDockWidget::showEvent(event);
    ensureTab();

    if (!m_initialWidthApplied) {
        m_initialWidthApplied = true;
        applyDockWidth(config_gui::kDetectionPanelInitialWidth);
    }
    updateTab();
}

void DetectionPanel::hideEvent(QHideEvent *event) {
    QDockWidget::hideEvent(event);
    updateTab();
}

void DetectionPanel::moveEvent(QMoveEvent *event) {
    QDockWidget::moveEvent(event);
    updateTab();
}

void DetectionPanel::resizeEvent(QResizeEvent *event) {
    QDockWidget::resizeEvent(event);
    updateTab();
}

void DetectionPanel::toggleCollapse() {
    if (!m_isCollapsed) {
        // --- Сворачиваем ---
        m_expandedWidth = width(); // запоминаем текущую ширину
        m_isCollapsed = true;

        m_expandedPage->hide();
        m_collapsedPage->show();

        const int w = config_gui::kDetectionPanelCollapsedWidth;
        applyWidthLimits(w, w);
        applyDockWidth(w);
    } else {
        // --- Разворачиваем ---
        m_isCollapsed = false;

        m_collapsedPage->hide();
        m_expandedPage->show();

        const int minW = config_gui::kDetectionPanelMinWidth;
        const int maxW = config_gui::kDetectionPanelMaxWidth;
        applyWidthLimits(minW, maxW);
        applyDockWidth(std::clamp(m_expandedWidth, minW, maxW));
    }
    updateTab();
}

void DetectionPanel::onDetectorContextMenu(const QPoint &pos) {
    // Проверяем, кликнули ли мы по конкретному элементу списка
    QListWidgetItem *item = m_detectorListWidget->itemAt(pos);
    if (!item)
        return;

    QMenu contextMenu(this);
    QAction *deleteAction = contextMenu.addAction("Delete Detector");

    // Показываем меню в точке клика курсора
    QAction *selectedAction = contextMenu.exec(m_detectorListWidget->mapToGlobal(pos));

    if (selectedAction == deleteAction) {
        QString detectorName = item->text();   // Берем уникальное имя из строки
        emit deleteDetectorRequested(detectorName); // Передаем его наверх
    }
}

void DetectionPanel::onCreateClicked() {
    emit createDetectorRequested();
}

void DetectionPanel::onDeleteClicked() {
    // Логика удаления
}