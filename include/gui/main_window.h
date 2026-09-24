#pragma once

#include "paint_canvas.h"

#include <QMainWindow>      // каркас главного окна
#include <QScrollArea>      // виджет полос прокрутки для холста
#include <QToolBar>         // панели и элементы управления
#include <QButtonGroup>
#include <QPushButton>

/**
 * @brief Главное окно приложения.
 *
 * Управляет компоновкой интерфейса, панелью инструментов
 * и содержит холст PaintCanvas внутри области прокрутки.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private:
    /**
     * @brief Настройка панели инструментов
     */
    void setupToolBar();

    /**
     * @brief Настройка центрального виджета
     */
    void setupCentralWidget();

    /**
    * @brief Создает виджет управления толщиной кисти (ползунок с кнопками "-" и "+")
    * @return Указатель на сформированный QWidget
    */
    QWidget* createPenWidthWidget();

    QWidget* createPenButton();

    /**
     * @brief Создает кнопку переключения в режим ластика
     * @param updateIndicator Функция-хелпер для обновления visual-индикатора цвета
     * @return Указатель на созданную QPushButton
     */
    QWidget* createEraserButton(const std::function<void(const QColor&)>& updateIndicator);

    /**
     * @brief Создает кнопку включения инструмента Заливка
     * @return Указатель на созданный QWidget
     */
    QWidget* createFillButton();

    /**
     * @brief Создает палитру пресетов цвета
     * @param updateIndicator Функция-хелпер для обновления visual-индикатора цвета
     * @return Указатель на сформированный QWidget
     */
    QWidget* createPaletteWidget(const std::function<void(const QColor&)>& updateIndicator);

    /**
     * @brief Создает кнопку вызова диалогового окна выбора произвольного цвета (Palette...)
     * @param updateIndicator Функция-хелпер для обновления visual-индикатора цвета
     * @return Указатель на созданную QPushButton
     */
    QWidget* createCustomColorButton(const std::function<void(const QColor&)>& updateIndicator);

    /**
     * @brief Создает кнопку полной очистки холста
     * @return Указатель на созданную QPushButton
     */
    QWidget* createClearButton();

    /**
     * @brief Создает кнопку включения инструмента «Пипетка» (Eyedropper)
     * @param updateIndicator Функция-хелпер для обновления visual-индикатора цвета
     * @return Указатель на созданную QPushButton
     */
    QWidget* createEyedropperButton(const std::function<void(const QColor&)>& updateIndicator);

    /**
     * @brief Создает виджет с кнопками отмены и повтора действий (Undo / Redo)
     * @return Указатель на созданный QWidget, содержащий кнопки управления историей
     */
    QWidget* createUndoRedoWidget(); // Создает кнопки Undo / Redo

    /**
     * @brief Настраивает горячие клавиши (хоткеи) для быстрого доступа к функциям
     * @details Регистрирует стандартные комбинации клавиш (например, Ctrl+Z для Undo / Ctrl+Y для Redo)
     */
    void setupShortcuts();          // Настройка хоткеев Ctrl+Z / Ctrl+Y

    // Интерфейс
    PaintCanvas* m_canvas{nullptr};
    QScrollArea* m_scrollArea{nullptr};
    QToolBar* m_toolBar{nullptr};
    QButtonGroup* m_toolGroup{nullptr};

    QPushButton* m_penBtn{nullptr};
    QPushButton* m_eraserBtn{nullptr};
    QPushButton* m_fillBtn{nullptr};
    QPushButton* m_eyedropperBtn{nullptr};
};