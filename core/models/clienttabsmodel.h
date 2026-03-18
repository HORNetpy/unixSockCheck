#ifndef CLIENTTABSMODEL_H
#define CLIENTTABSMODEL_H

#include <QAbstractListModel>
#include <QVector>

#include "clienttabstate.h"
#include "requesthistorymodel.h"

class ClientTabsModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    enum Role {
        TitleRole = Qt::UserRole + 1,
        TabRole
    };
    Q_ENUM(Role)

    explicit ClientTabsModel(QObject *parent = nullptr);
    ~ClientTabsModel() override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const;

    void setHistoryModel(RequestHistoryModel *historyModel);

    Q_INVOKABLE int addTab();
    Q_INVOKABLE void removeTab(int index);
    Q_INVOKABLE void renameTab(int index, const QString &title);
    Q_INVOKABLE QString tabTitle(int index) const;

signals:
    void countChanged();

private:
    ClientTabState *createTab(const QString &title);
    void connectHistorySignals(ClientTabState *tab);

    QVector<ClientTabState *> m_tabs;
    RequestHistoryModel *m_historyModel = nullptr;
    int m_tabCounter = 1;
};

#endif // CLIENTTABSMODEL_H
