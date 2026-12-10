#pragma once

#include <QHash>
#include <QMutex>
#include <QObject>
#include <QString>
#include <atomic>

class FileParser : public QObject
{
    Q_OBJECT

public:
    explicit FileParser(QObject *parent = nullptr);
    QList<QPair<QString, int>> topWords(int limit) const;
    void resetCancellation() { m_cancelRequested = false; }
    void cancel();

public slots:
    void parse(const QString &path);

signals:
    void progressChanged(int percent);
    void finished(int totalWords, int uniqueWords, qint64 elapsedMs);
    void errorOccurred(const QString &message);
    void cancelled();

private:
    static void mergeCounts(QHash<QString, int> &dst, const QHash<QString, int> &src);
    mutable QMutex m_mutex;
    QHash<QString, int> m_counts;
    std::atomic_bool m_cancelRequested = false;
};
