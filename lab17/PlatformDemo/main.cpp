#include <QApplication>
#include <QFontDatabase>
#include <QTextEdit>
#include <QTimer>

#include "mainwindow.h"
#include "platformservices.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QCoreApplication::setOrganizationName(QStringLiteral("University"));
    QCoreApplication::setApplicationName(QStringLiteral("PlatformDemo"));
    QCoreApplication::setApplicationVersion(QStringLiteral("1.0.0"));

    PlatformServices services;
    MainWindow window(nullptr, &services);
    window.show();

    // Трей создаётся после окна: значок и меню обращаются к готовому интерфейсу.
    services.initTray();

    const auto arguments = app.arguments();
    const int screenshot = arguments.indexOf("--screenshot");
    if (screenshot >= 0 && screenshot + 1 < arguments.size()) {
#ifdef Q_OS_WIN
        const int fontId = QFontDatabase::addApplicationFont("C:/Windows/Fonts/segoeui.ttf");
        if (fontId >= 0)
            app.setFont(QFont(QFontDatabase::applicationFontFamilies(fontId).value(0), 10));
#endif
        QTimer::singleShot(150, &window, [&] {
            QMetaObject::invokeMethod(&window, "showPaths");
            QMetaObject::invokeMethod(&window, "showEncodings");
            QMetaObject::invokeMethod(&window, "sendNotification");
            const auto report = window.findChild<QTextEdit *>()->toPlainText();
            const bool valid = report.contains(PlatformServices::platformName())
                && report.contains(QStringLiteral("Обратное чтение из UTF-8"));
            app.exit(window.grab().save(arguments.at(screenshot + 1)) && valid ? 0 : 1);
        });
    }

    return app.exec();
}
