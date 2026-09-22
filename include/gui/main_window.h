#pragma once

#include "paint_canvas.h"

#include <QMainWindow>      // каркас главного окна
#include <QScrollArea>      // виджет полос прокрутки для холста
#include <QToolBar>         // панели и элементы управления
#include <QSpinBox>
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

    // Интерфейс
    PaintCanvas* m_canvas{nullptr};
    QScrollArea* m_scrollArea{nullptr};
    QToolBar* m_toolBar{nullptr};

    // Элементы управления на панели
    QSpinBox* m_penWidthSpinBox{nullptr};
    QPushButton* m_colorButton{nullptr};
    QPushButton* m_clearButton{nullptr};
};