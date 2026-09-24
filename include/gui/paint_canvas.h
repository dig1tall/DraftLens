#pragma once            // вместо ifndef. Единственное включение в сборку проекта

#include "config.h"

#include <QWidget>      // базовый класс для всех элементов, от которого наследуем наше окно и холст
#include <QPainter>     // содержит основные методы для рисования
#include <QMouseEvent>  // класс событий мыши
#include <QResizeEvent> // класс для корректной обработки растягивания окна
#include <QImage>       // класс для хранения растрового изображения
#include <QColor>       // класс для хранения цвета пера
#include <QPoint>       // класс для хранения координат курсора
#include <QStack>

/**
 * @class PaintCanvas
 * @brief Виджет холста для интерактивного рисования мышью.
 *
 * Класс предоставляет возможность рисования графических линий на растровом
 * буфере QImage с поддержкой автоматического масштабирования и очистки.
 */
class PaintCanvas : public QWidget {    // Наследование от QWidget
    Q_OBJECT                            // обязательный макрос для наследников QWidget, добавляет метаинформацию

public:
    /**
     * @brief Режимы работы холста
     */
    enum class Tool {
        Pen,   ///< Обычное рисование кистью/ластиком
        Eraser, ///< Ластик
        Fill,   ///< Заливка замкнутой области (Flood Fill)
        Eyedropper ///< Пипетка
    };

    /**
     * @brief Конструктор холста рисования.
     * @param parent Указатель на родительский виджет (по умолчанию nullptr).
     */
    explicit PaintCanvas(QWidget* parent = nullptr); // explicit запретит неявное приведение типа. =nullptr если так, то создаст независимый объект

    /**
     * @brief Виртуальный деструктор по умолчанию.
     */
    ~PaintCanvas() override = default;

    /**
     * @brief Очищает холст, заливая буфер белым цветом.
     */

    void clearCanvas();

    void undo();
    void redo();
    bool canUndo() const;
    bool canRedo() const;

    /**
     * @brief Возвращает текущую копию растрового изображения холста.
     * @return Объект QImage с нарисованным содержимым.
     */
    QImage getImage() const;

    /**
     * @brief Возвращает текущую толщину пера в пикселях.
     * @return Числовое значение толщины пера.
     */
    int getPenWidth() const;

    /**
     * @brief Устанавливает новую толщину пера.
     * @param penWidth Новая толщина пера в пикселях.
     */
    void setPenWidth(int penWidth);

    /**
     * @brief Возвращает текущий цвет пера.
     * @return Объект QColor с текущим цветом.
     */
    QColor getPenColor() const;

    /**
     * @brief Устанавливает новый цвет пера.
     * @param penColor Новый цвет пера.
     */
    void setPenColor(const QColor& penColor);

    /**
     * @brief Возвращает текущий выбранный инструмент.
     * @return Значение enum Tool.
     */
    Tool getTool() const;

    /**
     * @brief Устанавливает текущий инструмент.
     * @param tool Новый инструмент (Pen или Fill).
     */
    void setTool(Tool tool);

    signals:
    /**
     * @brief Сигнал об изменении текущего инструмента (удобно для синхронизации кнопок)
     */
    void toolChanged(PaintCanvas::Tool tool);

    /**
     * @brief Сигнал о выборе цвета (при использовании пипетки).
     * @param color Выбранный цвет.
     */
    void colorPicked(const QColor& color);

protected:                              //закрыты для внешних, но открыты для наследников
    /**
     * @brief Обработчик события отрисовки виджета.
     * @param event Параметры события отрисовки Qt.
     */
    void paintEvent(QPaintEvent* event) override;       // override переопределяет базовую функцию

    /**
     * @brief Обработчик нажатия кнопки мыши.
     * @param event Параметры события мыши.
     */
    void mousePressEvent(QMouseEvent* event) override;

    /**
     * @brief Обработчик перемещения мыши с зажатой кнопкой.
     * @param event Параметры события мыши.
     */
    void mouseMoveEvent(QMouseEvent* event) override;

    /**
     * @brief Обработчик отпускания кнопки мыши.
     * @param event Параметры события мыши.
     */
    void mouseReleaseEvent(QMouseEvent* event) override;

    /**
     * @brief Обработчик изменения размеров холста.
     * @param event Параметры события изменения размера.
     */
    void resizeEvent(QResizeEvent* event) override;

private:
    /**
     * @brief Рисует линию на внутреннем буфере m_image от m_lastPoint до endPoint.
     * @param endPoint Конечная точка проведения линии.
     */
    void drawLineTo(const QPoint& endPoint);

    /**
     * @brief Выполняет заливку связной области заданным цветом.
     * @param startPos Начальные координаты для клика заливки.
     * @param newColor Цвет, которым будет закрашена область.
     */
    void floodFill(const QPoint& startPos, const QColor& newColor);

    /**
     * @brief Обновляет вид курсора мыши в зависимости от активного инструмента
     */
    void updateCursor();

    /**
     * @brief Сохраняет текущее состояние холста в стек отмены перед новым действием
     */
    void saveState();

    QImage m_image;                 ///< Растровый буфер, хранит все что нарисовали
    QPoint m_lastPoint;             ///< Предыдущее положение мыши
    bool m_isDrawing{false};        ///< Флаг текущего состояния рисования (true, если кнопка зажата).
    QColor m_penColor{config_gui::kDefaultPenColor};   ///< Текущий цвет пера.
    int m_penWidth{config_gui::kDefaultPenWidth};              ///< Толщина пера в пикселях.
    Tool m_currentTool{Tool::Pen};  ///< Текущий активный инструмент.

    QStack<QImage> m_undoStack;
    QStack<QImage> m_redoStack;
};