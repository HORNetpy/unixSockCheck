#ifndef REQUESTHISTORYPROXYMODEL_H
#define REQUESTHISTORYPROXYMODEL_H

#include <QSortFilterProxyModel>

class RequestHistoryModel;

class RequestHistoryProxyModel : public QSortFilterProxyModel
{
    Q_OBJECT
    Q_PROPERTY(QObject *sourceHistoryModel READ sourceHistoryModel WRITE setSourceHistoryModel NOTIFY sourceHistoryModelChanged)
    Q_PROPERTY(QString filterTabTitle READ filterTabTitle WRITE setFilterTabTitle NOTIFY filterTabTitleChanged)
    Q_PROPERTY(bool onlyCurrentTab READ onlyCurrentTab WRITE setOnlyCurrentTab NOTIFY onlyCurrentTabChanged)
    Q_PROPERTY(bool newestFirst READ newestFirst WRITE setNewestFirst NOTIFY newestFirstChanged)
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    explicit RequestHistoryProxyModel(QObject *parent = nullptr);

    QObject *sourceHistoryModel() const;
    void setSourceHistoryModel(QObject *model);

    QString filterTabTitle() const;
    void setFilterTabTitle(const QString &tabTitle);

    bool onlyCurrentTab() const;
    void setOnlyCurrentTab(bool value);

    bool newestFirst() const;
    void setNewestFirst(bool value);

    int count() const;

    Q_INVOKABLE void clear();

signals:
    void sourceHistoryModelChanged();
    void filterTabTitleChanged();
    void onlyCurrentTabChanged();
    void newestFirstChanged();
    void countChanged();

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;
    bool lessThan(const QModelIndex &sourceLeft, const QModelIndex &sourceRight) const override;

private:
    void applySort();
    RequestHistoryModel *historyModel() const;

    QString m_filterTabTitle;
    bool m_onlyCurrentTab = true;
    bool m_newestFirst = true;
};

#endif // REQUESTHISTORYPROXYMODEL_H
