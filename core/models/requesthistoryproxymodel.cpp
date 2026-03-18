#include "requesthistoryproxymodel.h"

#include "requesthistorymodel.h"
#include <QDateTime>

RequestHistoryProxyModel::RequestHistoryProxyModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{
    setDynamicSortFilter(true);
    setSortRole(RequestHistoryModel::TimestampRole);
    applySort();

    connect(this, &QSortFilterProxyModel::rowsInserted, this, &RequestHistoryProxyModel::countChanged);
    connect(this, &QSortFilterProxyModel::rowsRemoved, this, &RequestHistoryProxyModel::countChanged);
    connect(this, &QSortFilterProxyModel::modelReset, this, &RequestHistoryProxyModel::countChanged);
    connect(this, &QSortFilterProxyModel::layoutChanged, this, &RequestHistoryProxyModel::countChanged);
}

QObject *RequestHistoryProxyModel::sourceHistoryModel() const
{
    return sourceModel();
}

void RequestHistoryProxyModel::setSourceHistoryModel(QObject *model)
{
    if (sourceModel() == model) {
        return;
    }

    setSourceModel(qobject_cast<QAbstractItemModel *>(model));
    emit sourceHistoryModelChanged();
    emit countChanged();
    invalidateFilter();
    applySort();
}

QString RequestHistoryProxyModel::filterTabTitle() const
{
    return m_filterTabTitle;
}

void RequestHistoryProxyModel::setFilterTabTitle(const QString &tabTitle)
{
    if (m_filterTabTitle == tabTitle) {
        return;
    }

    m_filterTabTitle = tabTitle;
    emit filterTabTitleChanged();
    invalidateFilter();
    emit countChanged();
}

bool RequestHistoryProxyModel::onlyCurrentTab() const
{
    return m_onlyCurrentTab;
}

void RequestHistoryProxyModel::setOnlyCurrentTab(bool value)
{
    if (m_onlyCurrentTab == value) {
        return;
    }

    m_onlyCurrentTab = value;
    emit onlyCurrentTabChanged();
    invalidateFilter();
    emit countChanged();
}

bool RequestHistoryProxyModel::newestFirst() const
{
    return m_newestFirst;
}

void RequestHistoryProxyModel::setNewestFirst(bool value)
{
    if (m_newestFirst == value) {
        return;
    }

    m_newestFirst = value;
    emit newestFirstChanged();
    applySort();
}

int RequestHistoryProxyModel::count() const
{
    return rowCount();
}

void RequestHistoryProxyModel::clear()
{
    RequestHistoryModel *model = historyModel();
    if (!model) {
        return;
    }

    model->clear();
}

bool RequestHistoryProxyModel::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    if (!m_onlyCurrentTab) {
        return true;
    }

    if (m_filterTabTitle.isEmpty()) {
        return true;
    }

    const QModelIndex idx = sourceModel()->index(sourceRow, 0, sourceParent);
    const QString tabTitle = sourceModel()->data(idx, RequestHistoryModel::TabTitleRole).toString();
    return tabTitle == m_filterTabTitle;
}

bool RequestHistoryProxyModel::lessThan(const QModelIndex &sourceLeft, const QModelIndex &sourceRight) const
{
    const QString leftRaw = sourceModel()->data(sourceLeft, RequestHistoryModel::TimestampRole).toString();
    const QString rightRaw = sourceModel()->data(sourceRight, RequestHistoryModel::TimestampRole).toString();

    const QDateTime leftTs = QDateTime::fromString(leftRaw, Qt::ISODateWithMs);
    const QDateTime rightTs = QDateTime::fromString(rightRaw, Qt::ISODateWithMs);

    if (leftTs.isValid() && rightTs.isValid()) {
        return leftTs < rightTs;
    }

    return QSortFilterProxyModel::lessThan(sourceLeft, sourceRight);
}

void RequestHistoryProxyModel::applySort()
{
    sort(0, m_newestFirst ? Qt::DescendingOrder : Qt::AscendingOrder);
}

RequestHistoryModel *RequestHistoryProxyModel::historyModel() const
{
    return qobject_cast<RequestHistoryModel *>(sourceModel());
}
