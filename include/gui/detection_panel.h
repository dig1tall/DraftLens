#pragma once

#include <QDockWidget>
#include <QPointer>
#include <QWidget>
#include "core/i_shape_detector.h"

class QTreeWidget;
class QTreeWidgetItem;
class QListWidget;
class QPushButton;
class QToolButton;

/**
 * @brief Виджет с вертикальным текстом.
 * @details Используется в свернутой полоске DetectionPanel.
 */
class VerticalTextLabel : public QWidget {
    Q_OBJECT

public:

    explicit VerticalTextLabel(const QString &text, QWidget *parent = nullptr);

    /**
     * @brief Возвращает рекомендуемый размер виджета.
     * @return Размер, где ширина равна высоте строки, а высота — длине текста.
     */
    QSize sizeHint() const override;

    /**
     * @brief Возвращает минимально допустимый размер виджета.
     * @return Совпадает с sizeHint().
     */
    QSize minimumSizeHint() const override;

protected:
    /**
     * @brief Обработчик события перерисовки: рисует жирный текст, повернутый на -90°.
     * @param event Указатель на объект события отрисовки.
     */
    void paintEvent(QPaintEvent *event) override;

private:
    /**
     * @brief Возвращает жирную версию текущего шрифта виджета.
     * @return Шрифт с включенным полужирным начертанием.
     */
    QFont boldFont() const;

    QString m_text; ///< Отображаемый текст
};

/**
 * @brief Боковая панель управления детекторами и отображения найденных объектов.
 * @details Предоставляет интерфейс для добавления детекторов, просмотра списка активных
 *          детекторов и найденных объектов.
 */
class DetectionPanel : public QDockWidget {
    Q_OBJECT

public:

    explicit DetectionPanel(QWidget *parent = nullptr);

    ~DetectionPanel() override;

    /**
     * @brief Добавляет новый элемент детектора в список активных.
     * @param name Название детектора для отображения в списке.
     */
    void addDetectorItem(const QString &name);

    /**
     * @brief Удаляет элемент детектора из списка активных по индексу.
     * @param index Порядковый номер элемента в списке.
     */
    void removeDetectorItem(const QString &name);
    
    /**
     * @brief Обновляет список найденных объектов для указанного детектора в виде дерева с деталями.
     * @param detectorName Имя детектора, приславшего результаты.
     * @param objects Вектор распознанных объектов DetectedObject.
     */
    void updateDetectorObjects(const QString& detectorName, const std::vector<DetectedObject>& objects);
signals:
    /**
     * @brief Сигнал, запрашивающий создание нового экземпляра детектора.
     */
    void createDetectorRequested();

    /**
     * @brief Сигнал, запрашивающий удаление существующего детектора.
     * @param index Порядковый номер (индекс) детектора в списке для удаления.
     */
    void deleteDetectorRequested(const QString &detectorName);

protected:
    /**
     * @brief Обработчик показа панели.
     * @details При первом показе создает ярлычок и применяет начальную ширину.
     * @param event Указатель на объект события.
     */
    void showEvent(QShowEvent *event) override;

    /**
     * @brief Обработчик скрытия панели.
     * @param event Указатель на объект события.
     */
    void hideEvent(QHideEvent *event) override;

    /**
     * @brief Обработчик перемещения панели.
     * @param event Указатель на объект события.
     */
    void moveEvent(QMoveEvent *event) override;

    /**
     * @brief Обработчик изменения размера панели.
     * @param event Указатель на объект события.
     */
    void resizeEvent(QResizeEvent *event) override;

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
     * @brief Слот переключения состояния панели (свернуть/развернуть).
     * @details При сворачивании запоминает текущую ширину, при разворачивании
     *          восстанавливает ее в пределах [MinWidth, MaxWidth] из конфига.
     */
    void toggleCollapse();

    /**
     * @brief Слот для отображения контекстного меню при клике правой кнопкой мыши по списку детекторов.
     * @param pos Координаты точки клика относительно виджета списка.
     */
    void onDetectorContextMenu(const QPoint &pos);

private:
    /**
     * @brief Создает и компонует элементы интерфейса панели.
     * @details Формирует две страницы: развернутую (шапка + содержимое)
     *          и свернутую (вертикальный текст), а также связывает сигналы.
     */
    void setupUI();

    /**
     * @brief Устанавливает допустимый диапазон ширины панели.
     * @param minW Минимальная ширина в пикселях.
     * @param maxW Максимальная ширина в пикселях.
     */
    void applyWidthLimits(int minW, int maxW);

    /**
     * @brief Задает панели конкретную ширину через QMainWindow::resizeDocks().
     * @details Вызов откладывается до возврата в цикл событий, чтобы layout
     *          главного окна успел учесть новые ограничения ширины.
     * @param width Требуемая ширина в пикселях.
     */
    void applyDockWidth(int width);

    /**
     * @brief Создает ярлычок сворачивания, если он еще не создан.
     * @details Родителем ярлычка является главное окно, поэтому он может
     *          выступать за левую границу панели.
     */
    void ensureTab();

    /**
     * @brief Обновляет ярлычок: положение, видимость и направление стрелки.
     * @details Ставит его слева от панели по центру ее высоты. Стрелка смотрит
     *          вправо, когда панель развернута, и влево, когда свернута.
     */
    void updateTab();

    QWidget *m_rootWidget{nullptr}; ///< Корневой виджет панели, содержит обе страницы
    QWidget *m_expandedPage{nullptr}; ///< Страница развернутого состояния (шапка и содержимое)
    QWidget *m_collapsedPage{nullptr}; ///< Страница свернутого состояния (полоска с вертикальным текстом)

    QPointer<QToolButton> m_tab; ///< Ярлычок-закладка слева от панели (свернуть/развернуть)
    QPushButton *m_btnAdd{nullptr}; ///< Кнопка создания нового детектора («+ Add detector»)
    QListWidget *m_detectorListWidget{nullptr}; ///< Список активных детекторов
    QTreeWidget *m_objectListWidget{nullptr}; ///< Список найденных на холсте геометрических объектов

    bool m_isCollapsed{false}; ///< Текущее состояние панели (true — свернута)
    bool m_initialWidthApplied{false}; ///< Флаг однократного применения начальной ширины при первом показе
    int m_expandedWidth{0}; ///< Запомненная ширина панели в развернутом состоянии
};