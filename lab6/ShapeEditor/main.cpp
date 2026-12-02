#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    // Цикл событий доставляет mouse-события и выполняет update() -> paintEvent().
    return app.exec();
}