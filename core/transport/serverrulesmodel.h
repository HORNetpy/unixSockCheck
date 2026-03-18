#ifndef SERVERRULESMODEL_H
#define SERVERRULESMODEL_H

#include <QAbstractListModel>
#include <QVector>

class ServerRulesModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    enum Role {
        MatchTextRole = Qt::UserRole + 1,
        ResponseTextRole
    };
    Q_ENUM(Role)

    explicit ServerRulesModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const;

    Q_INVOKABLE int addRule(const QString &matchText = QString(), const QString &responseText = QString());
    Q_INVOKABLE void removeRule(int index);
    Q_INVOKABLE void setMatchText(int index, const QString &matchText);
    Q_INVOKABLE void setResponseText(int index, const QString &responseText);
    Q_INVOKABLE QString responseForRequest(const QString &request) const;

signals:
    void countChanged();

private:
    struct Rule {
        QString matchText;
        QString responseText;
    };

    QVector<Rule> m_rules;
};

#endif // SERVERRULESMODEL_H
