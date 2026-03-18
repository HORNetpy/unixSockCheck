#include "serverrulesmodel.h"

ServerRulesModel::ServerRulesModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int ServerRulesModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }

    return m_rules.size();
}

QVariant ServerRulesModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_rules.size()) {
        return QVariant();
    }

    const Rule &rule = m_rules.at(index.row());
    if (role == MatchTextRole) {
        return rule.matchText;
    }

    if (role == ResponseTextRole) {
        return rule.responseText;
    }

    return QVariant();
}

QHash<int, QByteArray> ServerRulesModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[MatchTextRole] = "matchText";
    roles[ResponseTextRole] = "responseText";
    return roles;
}

int ServerRulesModel::count() const
{
    return m_rules.size();
}

int ServerRulesModel::addRule(const QString &matchText, const QString &responseText)
{
    const int index = m_rules.size();
    beginInsertRows(QModelIndex(), index, index);
    m_rules.push_back({matchText, responseText});
    endInsertRows();
    emit countChanged();
    return index;
}

void ServerRulesModel::removeRule(int index)
{
    if (index < 0 || index >= m_rules.size()) {
        return;
    }

    beginRemoveRows(QModelIndex(), index, index);
    m_rules.removeAt(index);
    endRemoveRows();
    emit countChanged();
}

void ServerRulesModel::setMatchText(int index, const QString &matchText)
{
    if (index < 0 || index >= m_rules.size()) {
        return;
    }

    Rule &rule = m_rules[index];
    if (rule.matchText == matchText) {
        return;
    }

    rule.matchText = matchText;
    emit dataChanged(this->index(index), this->index(index), {MatchTextRole});
}

void ServerRulesModel::setResponseText(int index, const QString &responseText)
{
    if (index < 0 || index >= m_rules.size()) {
        return;
    }

    Rule &rule = m_rules[index];
    if (rule.responseText == responseText) {
        return;
    }

    rule.responseText = responseText;
    emit dataChanged(this->index(index), this->index(index), {ResponseTextRole});
}

QString ServerRulesModel::responseForRequest(const QString &request) const
{
    for (const Rule &rule : m_rules) {
        if (!rule.matchText.isEmpty() && request.contains(rule.matchText)) {
            return rule.responseText;
        }
    }

    return QString();
}
