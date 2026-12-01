#ifndef PURCHASE_DELEGATE_H
#define PURCHASE_DELEGATE_H

#include <QStyledItemDelegate>

// Делегат для ячеек списка покупок.
// Q_OBJECT НЕ нужен: класс только переопределяет виртуальные методы
// QStyledItemDelegate и не вводит своих сигналов, слотов или свойств.
class PurchaseDelegate : public QStyledItemDelegate
{
public:
    explicit PurchaseDelegate(QObject *parent = nullptr);

    // 1. Создание редактора ячейки (двойной клик -> QLineEdit).
    QWidget *createEditor(QWidget *parent,
                          const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override;

    // 2. Данные ИЗ модели В редактор при открытии.
    void setEditorData(QWidget *editor,
                       const QModelIndex &index) const override;

    // 3. Данные ИЗ редактора В модель при закрытии (сохранение).
    void setModelData(QWidget *editor,
                      QAbstractItemModel *model,
                      const QModelIndex &index) const override;

    // 4. Позиционирование редактора ровно поверх ячейки.
    void updateEditorGeometry(QWidget *editor,
                              const QStyleOptionViewItem &option,
                              const QModelIndex &index) const override;

    // 5. Отрисовка: базовая реализация + оверлей с save()/restore().
    void paint(QPainter *painter,
               const QStyleOptionViewItem &option,
               const QModelIndex &index) const override;
};

#endif // PURCHASE_DELEGATE_H