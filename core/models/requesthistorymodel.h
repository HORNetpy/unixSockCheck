#ifndef REQUESTHISTORYMODEL_H
#define REQUESTHISTORYMODEL_H

#include <QAbstractListModel>
#include <QDateTime>
#include <QVector>

class RequestHistoryModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    enum Role {
        TimestampRole = Qt::UserRole + 1,
        SocketPathRole,
        RequestRole,
        ResponseRole,
        StatusRole,
        DurationMsRole,
        TabTitleRole
    };
    Q_ENUM(Role)

    explicit RequestHistoryModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const;

    Q_INVOKABLE void clear();

    void addEntry(const QDateTime &timestamp,
                  const QString &socketPath,
                  const QString &request,
                  const QString &response,
                  const QString &status,
                  int durationMs,
                  const QString &tabTitle);

signals:
    void countChanged();

private:
    struct Entry {
        QDateTime timestamp;
        QString socketPath;
        QString request;
        QString response;
        QString status;
        int durationMs = 0;
        QString tabTitle;
    };

    void loadFromDisk();
    void saveToDisk() const;
    QString historyFilePath() const;

    QVector<Entry> m_entries;
};

#endif // REQUESTHISTORYMODEL_H
