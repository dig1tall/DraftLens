#pragma once            // вместо ifndef. Единственное включение в сборку проекта

#include "config.h"

#include <QWidget>      // базовый класс для всех элементов, от которого наследуем наше окно и холст
#include <QPainter>     // содержит основные методы для рисования
#include <QResizeEvent> // класс для корректной обработки растягивания окна
#include <QImage>       // класс для хранения растрового изображения
#include <QColor>       // класс для хранения цвета пера
#include <QPoint>       // класс для хранения координат курсора
#include <QStack>

/**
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
        Pen,        ///< Обычное рисование кистью/ластиком
        Eraser,     ///< Ластик
        Fill,       ///< Заливка замкнутой области (Flood Fill)
        Eyedropper  ///< Пипетка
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

    // ГЕТТЕРЫ И СЕТТЕРЫ
    /**
     * @brief Возвращает текущий выбранный инструмент.
     * @return Значение enum Tool.
     */
    Tool getTool() const;

    /**
     * @brief Устанавливает текущий инструмент.
     * @param tool Новый инструмент.
     */
    void setTool(Tool tool);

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
     * @brief Возвращает текущую копию растрового изображения холста.
     * @return Объект QImage с нарисованным содержимым.
     */
    QImage getImage() const;

    // ФАЙЛОВЫЕ
    /**
     * @brief Загружает изображение из файла на холст.
     * @param filePath Путь к файлу изображения.
     * @return true, если изображение успешно загружено; иначе false.
     */
    bool loadImage(const QString& filePath);

    /**
     * @brief Сохраняет текущее содержимое холста в файл.
     * @param filePath Путь для сохранения файла.
     * @param format Формат файла (например, "PNG", "JPG"). Если nullptr, формат определяется по расширению файла.
     * @return true, если изображение успешно сохранено; иначе false.
     */
    bool saveImage(const QString& filePath, const char* format = nullptr) const;

    // ИСТОРИЯ И ОЧИСТКА
    /**
     * @brief Очищает холст, заливая буфер белым цветом.
     */
    void clearCanvas();

    /**
    * @brief Отменяет последнее совершенное действие (Undo).
    * @details Возвращает состояние холста к предыдущему шагу из истории изменений.
    */
    void undo();

    /**
     * @brief Повторяет ранее отмененное действие (Redo).
     * @details Восстанавливает состояние холста, которое было отменено методом undo().
     */
    void redo();

    /**
     * @brief Проверяет возможность отмены действия.
     * @return true, если в истории есть действия для отмены; иначе false.
     */
    bool canUndo() const;

    /**
     * @brief Проверяет возможность повтора действия.
     * @return true, если есть отмененные действия, которые можно восстановить; иначе false.
     */
    bool canRedo() const;

    /**
     * @brief Изменяет размер растрового холста с сохранением нарисованного содержимого.
     * @param newWidth Новая ширина холста в пикселях.
     * @param newHeight Новая высота холста в пикселях.
     */
    void resizeCanvas(int newWidth, int newHeight);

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

    /**
     * @brief Сигнал об изменении положения курсора мыши на холсте.
     * @param pos Текущие координаты курсора относительно холста.
     */
    void mouseMoved(const QPoint& pos);

    /**
     * @brief Сигнал об изменении геометрических размеров холста.
     * @param newSize Новый размер холста в пикселях (ширина и высота).
     */
    void canvasResized(const QSize& newSize);

    /**
     * @brief Сигнал, служащий триггером для запуска фоновых детекторов.
     */
    void detectionRequested();

protected:                              //закрыты для внешних, но открыты для наследников
    // Обработчики событий Qt

    void paintEvent(QPaintEvent* event) override;       // override переопределяет базовую функцию
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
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

    QImage m_image; ///< Растровый буфер, хранит все что нарисовали
    QPoint m_lastPoint; ///< Предыдущее положение мыши
    bool m_isDrawing{false}; ///< Флаг текущего состояния рисования (true, если кнопка зажата).

    Tool m_currentTool{Tool::Pen}; ///< Текущий активный инструмент.
    QColor m_penColor{config_gui::kDefaultPenColor}; ///< Текущий цвет пера.
    int m_penWidth{config_gui::kDefaultPenWidth}; ///< Толщина пера в пикселях.

    QStack<QImage> m_undoStack; ///< Стек истории состояний холста для отмены действий (Undo).
    QStack<QImage> m_redoStack; ///< Стек отмененных состояний холста для их повтора (Redo).
};