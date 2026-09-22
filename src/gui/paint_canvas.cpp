#include "gui/paint_canvas.h" //поменять пути в CMakeList

#include "config.h"

#include <QPainter>

// Конструктор холста: передает родительский виджет базовому классу QWidget для управления памятью и отображения
PaintCanvas::PaintCanvas(QWidget* parent) : QWidget(parent) {

    setAttribute(Qt::WA_StaticContents);    // сохранение атрибутов холста при растягивании, защита от багов

    m_image = QImage(QSize(config_gui::kInitialCanvasWidth, config_gui::kInitialCanvasHeight),
                    QImage::Format_RGB32);
    m_image.fill(Qt::white);
}


void PaintCanvas::clearCanvas() {
    m_image.fill(Qt::white);
    update();
}

QImage PaintCanvas::getImage() const {return m_image;}

int PaintCanvas::getPenWidth() const {return m_penWidth;}

void PaintCanvas::setPenWidth(int penWidth) {m_penWidth = penWidth; update();}

QColor PaintCanvas::getPenColor() const {return m_penColor;}

void PaintCanvas::setPenColor(const QColor& penColor) {m_penColor = penColor; update();}

void PaintCanvas::paintEvent(QPaintEvent* event) {
    QPainter painter(this);             // создание объекта рисовалищика и передача ему указателя на текущий холст
    QRect dirtyRect = event->rect();    // выделяем только ту область которую необходимо перерисовать, а не всю матрицу
    painter.drawImage(dirtyRect, m_image, dirtyRect);   // перерисовываем только то что действительно изменилось
}

void PaintCanvas::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {    // проверяем только какая кнопка вызвал события, button в ед числе
        m_lastPoint = event->pos();
        m_isDrawing = true;
    }
}

void PaintCanvas::mouseMoveEvent(QMouseEvent* event) {
    if ((event->buttons() & Qt::LeftButton) && (m_isDrawing)) {    // buttons в мн числе, тк могут быть зажаты и другие кнопки
        drawLineTo(event->pos());
    }
}

void PaintCanvas::mouseReleaseEvent(QMouseEvent* event) {
    if ((event->button() == Qt::LeftButton) && (m_isDrawing)) {
        drawLineTo(event->pos());
        m_isDrawing = false;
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
    QPainter painter(&m_image);         // рисуем внутри буфера памяти, а не на экране
    painter.setPen(QPen(m_penColor, m_penWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin)); // настройка кисти
    painter.drawLine(m_lastPoint, endPoint);    // сам процесс рисования

    m_lastPoint = endPoint;             // обновление последней координаты
    update();                           // перерисовка виджета
}