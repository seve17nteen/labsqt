#include <QApplication>
#include <QIcon>
#include <QFontDatabase>
#include <QTextEdit>
#include <QTimer>

#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QCoreApplication::setOrganizationName(QStringLiteral("University"));
    QCoreApplication::setApplicationName(QStringLiteral("DeployDemo"));
    QCoreApplication::setApplicationVersion(QStringLiteral("1.0.0"));

    app.setWindowIcon(QIcon(QStringLiteral(":/icons/app.svg")));

    MainWindow window;
    window.show();

    const auto arguments = app.arguments();
    const int screenshot = arguments.indexOf("--screenshot");
    if (screenshot >= 0 && screenshot + 1 < arguments.size()) {
#ifdef Q_OS_WIN
        const int fontId = QFontDatabase::addApplicationFont("C:/Windows/Fonts/segoeui.ttf");
        if (fontId >= 0)
            app.setFont(QFont(QFontDatabase::applicationFontFamilies(fontId).value(0), 10));
#endif
        QTimer::singleShot(150, &window, [&] {
            QMetaObject::invokeMethod(&window, "checkEnvironment");
            const auto report = window.findChild<QTextEdit *>()->toPlainText();
            const bool valid = report.contains(QStringLiteral("пробной таблице: 2"))
                && report.contains(QStringLiteral("Текст из ресурсов прочитан"))
                && report.contains(QStringLiteral("Значок из ресурсов: загружен"));
            app.exit(window.grab().save(arguments.at(screenshot + 1)) && valid ? 0 : 1);
        });
    }

    return app.exec();
}
