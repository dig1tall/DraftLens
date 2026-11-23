#include "gui/paint_canvas.h"

#include "config.h"

#include <QPainter>
#include <QQueue>

// Конструктор холста: передает родительский виджет базовому классу QWidget для управления памятью и отображения
PaintCanvas::PaintCanvas(QWidget* parent) : QWidget(parent) {

    setAttribute(Qt::WA_StaticContents);    // сохранение атрибутов холста при растягивании, защита от багов

    m_image = QImage(QSize(config_gui::kInitialCanvasWidth, config_gui::kInitialCanvasHeight),
                    QImage::Format_RGB32);
    m_image.fill(Qt::white);

    setMouseTracking(true);
    updateCursor();
}


PaintCanvas::Tool PaintCanvas::getTool() const { return m_currentTool; }

void PaintCanvas::setTool(Tool tool) {
    if (m_currentTool != tool) {
        m_currentTool = tool;
        updateCursor();
        emit toolChanged(m_currentTool);
    }
}

int PaintCanvas::getPenWidth() const {return m_penWidth;}

void PaintCanvas::setPenWidth(int penWidth) {m_penWidth = penWidth;}

QColor PaintCanvas::getPenColor() const {return m_penColor;}

void PaintCanvas::setPenColor(const QColor& penColor) {m_penColor = penColor;}

QImage PaintCanvas::getImage() const {return m_image;}


bool PaintCanvas::loadImage(const QString& filePath) {
    QImage loadedImage;
    if (!loadedImage.load(filePath)) {
        return false;
    }

    saveState(); // Сохраняем предыдущий холст в Undo перед загрузкой нового изображения

    // Приводим к нашему формату RGB32 и задаем размер холста под картинку или подгоняем
    m_image = loadedImage.convertToFormat(QImage::Format_RGB32);
    setFixedSize(m_image.size());
    emit canvasResized(m_image.size());
    update();

    emit detectionRequested();
    return true;
}

bool PaintCanvas::saveImage(const QString& filePath, const char* format) const {
    return m_image.save(filePath, format);
}


void PaintCanvas::clearCanvas() {
    m_image.fill(Qt::white);
    update();
}

void PaintCanvas::undo() {
    if (!canUndo()) return;

    m_redoStack.push(m_image);
    m_image = m_undoStack.pop();
    update();
    emit detectionRequested();
}

void PaintCanvas::redo() {
    if (!canRedo()) return;

    m_undoStack.push(m_image);
    m_image = m_redoStack.pop();
    update();
    emit detectionRequested();
}

bool PaintCanvas::canUndo() const { return !m_undoStack.isEmpty(); }

bool PaintCanvas::canRedo() const { return !m_redoStack.isEmpty(); }

void PaintCanvas::resizeCanvas(int newWidth, int newHeight) {
    if (newWidth <= 0 || newHeight <= 0) return;
    if (newWidth == m_image.width() && newHeight == m_image.height()) return;

    saveState(); // Сохраняем в историю Undo перед изменением размера

    QImage newImage(QSize(newWidth, newHeight), QImage::Format_RGB32);
    newImage.fill(Qt::white);

    QPainter painter(&newImage);
    painter.drawImage(QPoint(0, 0), m_image);
    m_image = newImage;

    setFixedSize(m_image.size());
    update();

    emit canvasResized(m_image.size());
    emit detectionRequested();
}

void PaintCanvas::paintEvent(QPaintEvent* event) {
    QPainter painter(this);             // создание объекта рисовалищика и передача ему указателя на текущий холст
    QRect dirtyRect = event->rect();    // выделяем только ту область которую необходимо перерисовать, а не всю матрицу
    painter.drawImage(dirtyRect, m_image, dirtyRect);   // перерисовываем только то что действительно изменилось
}

void PaintCanvas::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        if (m_currentTool == Tool::Fill) {
            saveState();
            floodFill(event->pos(), m_penColor);
            emit detectionRequested();
        } else if (m_currentTool == Tool::Eyedropper) {
            m_isDrawing = false;
            // Считываем цвет пикселя в точке клика
            if (m_image.rect().contains(event->pos())) {
                QColor pickedColor = m_image.pixelColor(event->pos());
                setPenColor(pickedColor);
                emit colorPicked(pickedColor);
                setTool(Tool::Pen);
            }
        } else {
            saveState();
            m_lastPoint = event->pos();
            m_isDrawing = true;
            if (m_currentTool == Tool::Pen || m_currentTool == Tool::Eraser) {
                drawLineTo(event->pos());
            }
        }
    }
}

void PaintCanvas::mouseMoveEvent(QMouseEvent* event) {
    emit mouseMoved(event->pos());

    if ((event->buttons() & Qt::LeftButton) && m_isDrawing &&
        (m_currentTool == Tool::Pen || m_currentTool == Tool::Eraser)) {
        drawLineTo(event->pos());
        }
}

void PaintCanvas::mouseReleaseEvent(QMouseEvent* event) {
    if ((event->button() == Qt::LeftButton) && (m_isDrawing)) {
        if (m_currentTool == Tool::Pen || m_currentTool == Tool::Eraser) {
            drawLineTo(event->pos());
        }
        m_isDrawing = false;
        emit detectionRequested();
    }
}

void PaintCanvas::resizeEvent(QResizeEvent* event) {
    if (width() > m_image.width() || height() > m_image.height()) {
        int newWidth = qMax(width() + config_gui::kDefaultResizeMargin, m_image.width());
        int newHeight = qMax(height() + config_gui::kDefaultResizeMargin, m_image.height());

        QImage newImage(QSize(newWidth, newHeight), QImage::Format_RGB32);
        newImage.fill(Qt::white);

        QPainter painter(&newImage);
        painter.drawImage(QPoint(0,0), m_image);
        m_image = newImage;
    }
    QWidget::resizeEvent(event); // базовая реализация родительского класса для корректного завершения обработки
}


void PaintCanvas::drawLineTo(const QPoint& endPoint) {
    QPainter painter(&m_image);

    // Если активен ластик — рисуем белым (цветом холста), иначе текущим m_penColor
    QColor activeColor = (m_currentTool == Tool::Eraser) ? Qt::white : m_penColor;

    if (m_lastPoint == endPoint) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(activeColor);
        const qreal radius = qMax(0.5, m_penWidth / 2.0);
        painter.drawEllipse(QPointF(endPoint), radius, radius);
    } else {
        painter.setPen(QPen(activeColor, m_penWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawLine(m_lastPoint, endPoint);
    }

    m_lastPoint = endPoint;
    update();
}

void PaintCanvas::floodFill(const QPoint& startPos, const QColor& newColor) {
    if (!m_image.rect().contains(startPos)) return;

    // В формате RGB32 сравниваем цвета по rgb() для точности
    QRgb targetColor = m_image.pixel(startPos);
    QRgb fillColor = newColor.rgb();

    if (targetColor == fillColor) return;

    QQueue<QPoint> queue;
    queue.enqueue(startPos);
    m_image.setPixel(startPos, fillColor);

    const int w = m_image.width();
    const int h = m_image.height();

    while (!queue.isEmpty()) {
        QPoint p = queue.dequeue();

        static const QPoint directions[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (const auto& dir : directions) {
            QPoint neighbor = p + dir;

            if (neighbor.x() >= 0 && neighbor.x() < w &&
                neighbor.y() >= 0 && neighbor.y() < h) {
                if (m_image.pixel(neighbor) == targetColor) {
                    m_image.setPixel(neighbor, fillColor);
                    queue.enqueue(neighbor);
                }
                }
        }
    }
    update();
}

void PaintCanvas::updateCursor() {
    switch (m_currentTool) {
        case Tool::Pen:
            setCursor(Qt::CrossCursor);
            break;
        case Tool::Eraser:
        case Tool::Fill:
            setCursor(Qt::PointingHandCursor);
            break;
        case Tool::Eyedropper:
            setCursor(Qt::CrossCursor); // Или кастомный курсор пипетки
            break;
    }
}

void PaintCanvas::saveState() {
    m_undoStack.push(m_image);
    if (m_undoStack.size() > config_gui::kMaxUndoSteps) {
        m_undoStack.removeFirst();
    }
    // При совершении нового действия ветка Redo очищается
    m_redoStack.clear();
}