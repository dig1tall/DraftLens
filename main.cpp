#include <QApplication>
#include <QMainWindow>
#include <QLabel>
#include <QImage>
#include <QPixmap>
#include <opencv2/opencv.hpp>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Создаем матрицу OpenCV 400x400
    cv::Mat mat(400, 400, CV_8UC3, cv::Scalar(30, 30, 30));
    // Рисуем зеленый круг в центре
    cv::circle(mat, cv::Point(200, 200), 100, cv::Scalar(0, 255, 0), -1);

    // Конвертируем cv::Mat (BGR) в QImage (RGB)
    cv::Mat rgbMat;
    cv::cvtColor(mat, rgbMat, cv::COLOR_BGR2RGB);
    QImage qimg(rgbMat.data, rgbMat.cols, rgbMat.rows, static_cast<int>(rgbMat.step), QImage::Format_RGB888);

    // Выводим картинку в Qt окно
    QMainWindow window;
    window.setWindowTitle("Qt6 + OpenCV Test");

    QLabel *label = new QLabel(&window);
    label->setPixmap(QPixmap::fromImage(qimg));
    window.setCentralWidget(label);
    window.resize(400, 400);

    window.show();
    return app.exec();
}