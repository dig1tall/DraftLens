#include "gui/paint_canvas.h"
#include "gui/main_window.h"
#include "config.h"

#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.showMaximized();

    return app.exec();

}