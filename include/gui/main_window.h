#pragma once

#include "paint_canvas.h"
#include "detection_panel.h"
#include "../core/detection_worker.h"

#include <functional>
#include <QMainWindow>      // каркас главного окна
#include <QScrollArea>      // виджет полос прокрутки для холста
#include <QToolBar>         // панели и элементы управления
#include <QButtonGroup>
#include <QPushButton>
#include <QLabel>
#include <QVector>
#include <QThread>

/**
 * @brief Главное окно приложения DraftLens.
 *
 * Управляет компоновкой интерфейса, главным меню, панелью инструментов
 * и содержит холст PaintCanvas внутри области прокрутки.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    /**
     * @brief Структура, хранящая информацию об активном детекторе.
     */
    struct ActiveDetectorInfo {
        QString name;
        QThread* thread{nullptr};
        DetectionWorker* worker{nullptr};
    };

    /**
     * @brief Конструктор главного окна.
     * @param parent Указатель на родительский виджет.
     */
    explicit MainWindow(QWidget* parent = nullptr);

    /**
     * @brief Деструктор главного окна.
     */
    ~MainWindow() override;

private:
    // ИНИЦИАЛИЗАЦИЯ ИНТЕРФЕЙСА
    /**
     * @brief Настройка центрального виджета
     */
    void setupCentralWidget();

    /**
     * @brief Настройка панели инструментов
     */
    void setupToolBar();

    /**
     * @brief Настраивает верхнее меню приложения.
     */
    void setupMenuBar();

    /**
     * @brief Настраивает строку состояния приложения.
     * @details Добавляет индикаторы текущих координат курсора и размера холста.
     */
    void setupStatusBar();

    /**
     * @brief Настраивает боковой виджет управления детекторами (DetectionPanel).
     * @details Добавляет панель в правую область док-виджетов и связывает её сигналы.
     */
    void setupDetectionPanel();

    /**
     * @brief Настраивает глобальные горячие клавиши.
     */
    void setupShortcuts();          // Настройка хоткеев Ctrl+Z / Ctrl+Y


    // СОЗДАНИЕ КОМПОНЕНТОВ
    /**
     * @brief Создает виджет с кнопками отмены и повтора действий.
     */
    QWidget* createUndoRedoWidget(); // Создает кнопки Undo / Redo

    /**
    * @brief Создает виджет управления толщиной кисти.
    */
    QWidget* createPenWidthWidget();

    /**
     * @brief Создает кнопку выбора инструмента "Кисть".
     */
    QWidget* createPenButton();

    /**
     * @brief Создает кнопку выбора инструмента "Ластик".
     */
    QWidget* createEraserButton();

    /**
     * @brief Создает кнопку выбора инструмента "Заливка".
     */
    QWidget* createFillButton();

    /**
     * @brief Создает кнопку включения инструмента "Пипетка".
     * @param updateIndicator Функция-хелпер для обновления визуального индикатора цвета
     */
    QWidget* createEyedropperButton(const std::function<void(const QColor&)>& updateIndicator);

    /**
     * @brief Создает кнопку полной очистки холста.
     */
    QWidget* createClearButton();

    /**
     * @brief Создает палитру пресетов цвета.
     * @param updateIndicator Функция-хелпер для обновления визуального индикатора цвета
     */
    QWidget* createPaletteWidget(const std::function<void(const QColor&)>& updateIndicator);

    /**
     * @brief Создает кнопку вызова диалогового окна выбора произвольного цвета.
     * @param updateIndicator Функция-хелпер для обновления визуального индикатора цвета
     */
    QWidget* createCustomColorButton(const std::function<void(const QColor&)>& updateIndicator);


    // ОБРАБОТЧИК ДЕЙСТВИЙ МЕНЮ
    /**
     * @brief Создает новое чистое изображение (сбрасывает холст и путь к файлу).
     */
    void newImage();

    /**
     * @brief Вызывает диалог открытия файла изображения.
     */
    void openFile();

    /**
     * @brief Сохраняет текущее изображение в имеющийся файл.
     * @return true, если сохранение прошло успешно.
     */
    bool saveFile();

    /**
     * @brief Вызывает диалоговое окно для сохранения изображения.
     * @return true, если сохранение прошло успешно.
     */
    bool saveFileAs();

    /**
     * @brief Вызывает диалоговое окно для изменения размеров холста.
     */
    void resizeCanvasDialog();

    /**
     * @brief Вызывает диалоговое окно "О программе".
     */
    void showAboutDialog();

    /**
     * @brief Запуск анализа изображения всеми активными детекторами.
     */
    void runDetection();

    // Интерфейс
    PaintCanvas* m_canvas{nullptr}; ///< Виджет интерактивного холста
    QScrollArea* m_scrollArea{nullptr}; ///< Область прокрутки для холста
    QToolBar* m_toolBar{nullptr}; ///< Главная панель инструментов
    QButtonGroup* m_toolGroup{nullptr}; ///< Группа эксклюзивного выбора инструментов
    DetectionPanel* m_detectionPanel{nullptr}; ///< Боковая панель управления детекторами и найденными объектами

    QPushButton* m_penBtn{nullptr}; ///< Кнопка инструмента «Кисть»
    QPushButton* m_eraserBtn{nullptr}; ///< Кнопка инструмента «Ластик»
    QPushButton* m_fillBtn{nullptr}; ///< Кнопка инструмента «Заливка»
    QPushButton* m_eyedropperBtn{nullptr}; ///< Кнопка инструмента «Пипетка»

    QLabel* m_statusPosLabel{nullptr}; ///< Метка координат курсора
    QLabel* m_statusSizeLabel{nullptr}; ///< Метка размера холста

    int m_nextDetectorId{1}; ///< Уникальный генератор ID для детекторов
    QVector<ActiveDetectorInfo> m_activeDetectors; ///< Список активных детекторов

    QString m_currentFilePath; ///< Путь к текущему открытому или сохраненному файлу изображения
};