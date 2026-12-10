#pragma once

#include <QWidget>

class QCloseEvent;
class QLabel;
class QLineEdit;
class QPlainTextEdit;

class Window : public QWidget
{
public:
    Window();

protected:
    bool event(QEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    void log(const QString &line);
    bool save();
    void newSession();
    void find();

    QLineEdit *m_digits;
    QLineEdit *m_plain;
    QPlainTextEdit *m_log;
    QLabel *m_status;
    int m_blocked = 0;
};
