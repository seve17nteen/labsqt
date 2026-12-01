#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    // Без цикла событий не будет перерисовок по сигналам модели
    // и открытия редактора по двойному клику.
    return app.exec();
}