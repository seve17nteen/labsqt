#include "window.h"
#include "digitfilter.h"

#include <QApplication>
#include <QCheckBox>
#include <QCloseEvent>
#include <QDebug>
#include <QFormLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSaveFile>
#include <QShortcut>
#include <QTextCursor>

Window::Window()
    : m_digits(new QLineEdit(this)),
      m_plain(new QLineEdit(this)),
      m_log(new QPlainTextEdit(this)),
      m_status(new QLabel(this))
{
    setWindowTitle(QStringLiteral("Фильтр событий Qt"));
    resize(650, 400);

    m_digits->setObjectName("digits");
    m_plain->setObjectName("plain");
    m_digits->setAcceptDrops(true);
    m_digits->setPlaceholderText(QStringLiteral("Введите abc123"));
    m_plain->setPlaceholderText(QStringLiteral("Введите любой текст"));
    m_log->setReadOnly(true);
    m_log->setMaximumBlockCount(300);
    m_status->setWordWrap(true);

    auto *layout = new QVBoxLayout(this);
    auto *fields = new QFormLayout;
    fields->addRow(QStringLiteral("Поле для цифр"), m_digits);
    fields->addRow(QStringLiteral("Обычное поле"), m_plain);
    layout->addLayout(fields);

    auto *filter = new DigitFilter(this);
    auto *enabled = new QCheckBox(QStringLiteral("Фильтр цифр включён"), this);
    enabled->setChecked(true);
    m_digits->installEventFilter(filter);
    connect(enabled, &QCheckBox::toggled, this, [this, filter](bool on) {
        if (on)
            m_digits->installEventFilter(filter);
        else
            m_digits->removeEventFilter(filter);
        log(on ? QStringLiteral("[FILTER] установлен")
               : QStringLiteral("[FILTER] снят"));
    });
    connect(filter, &DigitFilter::inputBlocked, this, [this](const QString &reason) {
        m_status->setText(QStringLiteral("Заблокировано событий: %1").arg(++m_blocked));
        log(QStringLiteral("[BLOCK] %1").arg(reason));
    });
    layout->addWidget(enabled);

    auto *buttons = new QHBoxLayout;
    auto addButton = [this, buttons](const QString &title, auto action) {
        auto *button = new QPushButton(title, this);
        connect(button, &QPushButton::clicked, this, action);
        buttons->addWidget(button);
    };
    addButton(QStringLiteral("Сохранить (Ctrl+S)"), &Window::save);
    addButton(QStringLiteral("Новая сессия (Ctrl+N)"), &Window::newSession);
    addButton(QStringLiteral("Найти в журнале (Ctrl+F)"), &Window::find);
    buttons->addStretch();
    layout->addLayout(buttons);
    layout->addWidget(m_log, 1);
    layout->addWidget(m_status);

    auto *saveKey = new QShortcut(QKeySequence::Save, this);
    saveKey->setContext(Qt::ApplicationShortcut);
    connect(saveKey, &QShortcut::activated, this, &Window::save);
    auto *newKey = new QShortcut(QKeySequence::New, this);
    newKey->setContext(Qt::ApplicationShortcut);
    connect(newKey, &QShortcut::activated, this, &Window::newSession);
    auto *findKey = new FindShortcut(this);
    qApp->installEventFilter(findKey);
    connect(findKey, &FindShortcut::requested, this, &Window::find, Qt::QueuedConnection);

    log(QStringLiteral("Готово. Цифровое поле защищено фильтром."));
}

void Window::log(const QString &line)
{
    m_log->appendPlainText(line);
    qInfo().noquote() << line;
}

bool Window::save()
{
    QSaveFile file("session.txt");
    const auto data = QStringLiteral("Цифры: %1\nТекст: %2\nБлокировок: %3\n\n%4\n")
        .arg(m_digits->text(), m_plain->text()).arg(m_blocked).arg(m_log->toPlainText()).toUtf8();
    if (!file.open(QIODevice::WriteOnly) || file.write(data) != data.size() || !file.commit()) {
        log(QStringLiteral("[SAVE] Ошибка: %1").arg(file.errorString()));
        return false;
    }
    log(QStringLiteral("[HOTKEY] Сессия сохранена в session.txt"));
    return true;
}

void Window::newSession()
{
    m_digits->clear();
    m_plain->clear();
    m_log->clear();
    m_blocked = 0;
    m_status->clear();
    m_digits->setFocus();
    log(QStringLiteral("[HOTKEY] Начата новая сессия"));
}

void Window::find()
{
    bool ok = false;
    const QString query = QInputDialog::getText(this, QStringLiteral("Поиск"),
        QStringLiteral("Текст в журнале"), QLineEdit::Normal, {}, &ok);
    if (!ok || query.isEmpty())
        return;
    auto cursor = m_log->document()->find(query);
    log(cursor.isNull() ? QStringLiteral("[HOTKEY] Совпадений нет")
                        : QStringLiteral("[HOTKEY] Совпадение выделено"));
    if (!cursor.isNull()) {
        m_log->setTextCursor(cursor);
        m_log->setFocus();
    }
}

bool Window::event(QEvent *event)
{
    if (event->type() == QEvent::WindowActivate || event->type() == QEvent::WindowDeactivate)
        qInfo() << "[EVENT]" << event->type();
    return QWidget::event(event);
}

void Window::closeEvent(QCloseEvent *event)
{
    const auto choice = QMessageBox::question(this, QStringLiteral("Выход"),
        QStringLiteral("Сохранить сессию перед выходом?"),
        QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel, QMessageBox::Cancel);
    if (choice == QMessageBox::Cancel || (choice == QMessageBox::Yes && !save())) {
        log(QStringLiteral("[CLOSE] закрытие отменено"));
        event->ignore();
        return;
    }
    qInfo() << "[CLOSE] окно закрыто";
    event->accept();
}
