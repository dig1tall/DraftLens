#include "gui/paint_canvas.h"
#include "config.h"

#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    //Создание холста
    PaintCanvas canvas;
    canvas.setWindowTitle("DraftLens");
    canvas.resize(config_gui::kInitialCanvasWidth, config_gui::kInitialCanvasWidth);
    canvas.show();

    // Цикл обработки событий
    return app.exec();

}