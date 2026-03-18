#include "clienttabsmodel.h"

#include <QDateTime>

ClientTabsModel::ClientTabsModel(QObject *parent)
    : QAbstractListModel(parent)
{
    addTab();
}

ClientTabsModel::~ClientTabsModel()
{
    qDeleteAll(m_tabs);
    m_tabs.clear();
}

int ClientTabsModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }

    return m_tabs.size();
}

QVariant ClientTabsModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_tabs.size()) {
        return QVariant();
    }

    ClientTabState *tab = m_tabs.at(index.row());
    if (role == TitleRole) {
        return tab->title();
    }

    if (role == TabRole) {
        return QVariant::fromValue(static_cast<QObject *>(tab));
    }

    return QVariant();
}

QHash<int, QByteArray> ClientTabsModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[TitleRole] = "title";
    roles[TabRole] = "tab";
    return roles;
}

int ClientTabsModel::count() const
{
    return m_tabs.size();
}

void ClientTabsModel::setHistoryModel(RequestHistoryModel *historyModel)
{
    m_historyModel = historyModel;
}

int ClientTabsModel::addTab()
{
    const QString title = QStringLiteral("Request %1").arg(m_tabCounter++);
    ClientTabState *tab = createTab(title);

    const int index = m_tabs.size();
    beginInsertRows(QModelIndex(), index, index);
    m_tabs.push_back(tab);
    endInsertRows();
    emit countChanged();

    return index;
}

void ClientTabsModel::removeTab(int index)
{
    if (m_tabs.size() <= 1 || index < 0 || index >= m_tabs.size()) {
        return;
    }

    beginRemoveRows(QModelIndex(), index, index);
    ClientTabState *tab = m_tabs.takeAt(index);
    endRemoveRows();
    emit countChanged();

    tab->deleteLater();
}

void ClientTabsModel::renameTab(int index, const QString &title)
{
    if (index < 0 || index >= m_tabs.size()) {
        return;
    }

    ClientTabState *tab = m_tabs.at(index);
    tab->setTitle(title);
    emit dataChanged(this->index(index), this->index(index), {TitleRole});
}

QString ClientTabsModel::tabTitle(int index) const
{
    if (index < 0 || index >= m_tabs.size()) {
        return QString();
    }

    return m_tabs.at(index)->title();
}

ClientTabState *ClientTabsModel::createTab(const QString &title)
{
    ClientTabState *tab = new ClientTabState(this);
    tab->setTitle(title);
    connectHistorySignals(tab);
    return tab;
}

void ClientTabsModel::connectHistorySignals(ClientTabState *tab)
{
    UnixSocketClient *client = tab->client();

    connect(client, &UnixSocketClient::responseReceived, this,
            [this, tab, client](const QString &request, const QString &response, int durationMs) {
        if (!m_historyModel) {
            return;
        }

        m_historyModel->addEntry(QDateTime::currentDateTime(),
                                 client->socketPath(),
                                 request,
                                 response,
                                 QStringLiteral("ok"),
                                 durationMs,
                                 tab->title());
    });

    connect(client, &UnixSocketClient::requestFailed, this,
            [this, tab, client](const QString &request, const QString &error, int durationMs) {
        if (!m_historyModel) {
            return;
        }

        m_historyModel->addEntry(QDateTime::currentDateTime(),
                                 client->socketPath(),
                                 request,
                                 error,
                                 QStringLiteral("error"),
                                 durationMs,
                                 tab->title());
    });
}
