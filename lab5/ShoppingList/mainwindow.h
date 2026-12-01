#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>

class QListView;
class QStringListModel;
class QLineEdit;
class QPushButton;
class QLabel;
class QHBoxLayout;
class QVBoxLayout;

class MainWindow : public QWidget
{
    Q_OBJECT // нужен: здесь слоты кнопок CRUD

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void addItem();         // добавить из поля ввода
    void removeSelected();  // удалить выделенную строку
    void clearAll();        // очистить список

private:
    void setupUi();
    void refreshStatus();   // обновить счётчик и кнопку «Удалить»

    QStringListModel *m_model;   // ЕДИНСТВЕННЫЙ источник данных
    QListView *m_view;           // представление
    QLineEdit *m_input;
    QLabel *m_status;
    QPushButton *m_addBtn;
    QPushButton *m_removeBtn;
    QPushButton *m_clearBtn;
    QVBoxLayout *m_rootLayout;
    QHBoxLayout *m_inputRow;
    QHBoxLayout *m_btnRow;
};

#endif // MAINWINDOW_H