#pragma once

#include <QDockWidget>
#include <QListWidget>
#include <QPushButton>
#include <QPainter>
#include <QMouseEvent>


/**
 * @brief Кастомный интерактивный заголовок панели управления.
 * @details Класс отвечает за отображение шапки панели как в развернутом (горизонтальном),
 *          так и в свернутом (вертикальном) состояниях, а также обрабатывает клики мыши
 *          для сворачивания и разворачивания панели.
 */
class DetectionPanelHeader : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Конструктор заголовка панели.
     * @param parent Указатель на родительский виджет (по умолчанию nullptr).
     */
    explicit DetectionPanelHeader(QWidget *parent = nullptr);

    /**
     * @brief Виртуальный деструктор по умолчанию.
     */
    ~DetectionPanelHeader() override = default;

    /**
     * @brief Устанавливает состояние сворачивания шапки.
     * @param collapsed True, если панель свернута в вертикальную полоску; false — если развернута.
     */
    void setCollapsed(bool collapsed);

signals:
    /**
     * @brief Сигнал, испускаемый при клике на заголовок для переключения состояния (свернуть/развернуть).
     */
    void toggled();

protected:
    /**
     * @brief Обработчик события нажатия кнопки мыши по заголовку.
     * @param event Указатель на объект события мыши.
     */
    void mousePressEvent(QMouseEvent *event) override;

    /**
     * @brief Обработчик события перерисовки виджета заголовка.
     * @param event Указатель на объект события отрисовки.
     */
    void paintEvent(QPaintEvent *event) override;

private:
    bool m_isCollapsed{false}; ///< Флаг текущего состояния (свернута/развернута)
};

/**
 * @brief Боковая панель управления детекторами и отображения найденных объектов.
 * @details Предоставляет пользовательский интерфейс для добавления новых детекторов,
 *          управления списком активных экземпляров и просмотра результатов анализа геометрии.
 *          Поддерживает фиксацию справа и компактное сворачивание в вертикальную полоску.
 */
class DetectionPanel : public QDockWidget {
    Q_OBJECT

public:
    /**
     * @brief Конструктор боковой панели управления.
     * @param parent Указатель на родительский виджет (по умолчанию nullptr).
     */
    explicit DetectionPanel(QWidget *parent = nullptr);

    /**
     * @brief Виртуальный деструктор по умолчанию.
     */
    ~DetectionPanel() override = default;

signals:
    /**
     * @brief Сигнал, запрашивающий создание нового экземпляра детектора.
     */
    void createDetectorRequested();

    /**
     * @brief Сигнал, запрашивающий удаление существующего детектора.
     * @param index Порядковый номер (индекс) детектора в списке для удаления.
     */
    void deleteDetectorRequested(int index);

private slots:
    /**
     * @brief Слот-обработчик нажатия на кнопку создания детектора.
     */
    void onCreateClicked();

    /**
     * @brief Слот-обработчик запроса удаления детектора.
     */
    void onDeleteClicked();

    /**
     * @brief Слот переключения состояния панели (сворачивание/разворачивание).
     */
    void toggleCollapse();

private:
    /**
     * @brief Инициализирует и компонует графические элементы интерфейса панели.
     */
    void setupUI();

    QWidget* m_contentContainer{nullptr}; ///< Внутренний контейнер со всеми элементами интерфейса (для скрытия)
    DetectionPanelHeader* m_headerWidget{nullptr}; ///< Интерактивная шапка панели с поддержкой вертикального текста
    QPushButton* m_btnAdd{nullptr}; ///< Кнопка создания нового детектора («+ Add detector»)
    QListWidget* m_detectorListWidget{nullptr}; ///< Список активных работающих детекторов
    QListWidget* m_objectListWidget{nullptr}; ///< Список найденных на холсте геометрических объектов (блок OBJ)
    bool m_isCollapsed{false}; ///< Текущее состояние панели (true — свернута, false — развернута)
};