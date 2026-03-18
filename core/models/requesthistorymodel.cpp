#include "requesthistorymodel.h"

#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>

RequestHistoryModel::RequestHistoryModel(QObject *parent)
    : QAbstractListModel(parent)
{
    loadFromDisk();
}

int RequestHistoryModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }

    return m_entries.size();
}

QVariant RequestHistoryModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size()) {
        return QVariant();
    }

    const Entry &entry = m_entries.at(index.row());
    switch (role) {
    case TimestampRole:
        return entry.timestamp.toString(Qt::ISODateWithMs);
    case SocketPathRole:
        return entry.socketPath;
    case RequestRole:
        return entry.request;
    case ResponseRole:
        return entry.response;
    case StatusRole:
        return entry.status;
    case DurationMsRole:
        return entry.durationMs;
    case TabTitleRole:
        return entry.tabTitle;
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> RequestHistoryModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[TimestampRole] = "timestamp";
    roles[SocketPathRole] = "socketPath";
    roles[RequestRole] = "request";
    roles[ResponseRole] = "response";
    roles[StatusRole] = "status";
    roles[DurationMsRole] = "durationMs";
    roles[TabTitleRole] = "tabTitle";
    return roles;
}

int RequestHistoryModel::count() const
{
    return m_entries.size();
}

void RequestHistoryModel::clear()
{
    if (m_entries.isEmpty()) {
        return;
    }

    beginResetModel();
    m_entries.clear();
    endResetModel();
    emit countChanged();
    saveToDisk();
}

void RequestHistoryModel::addEntry(const QDateTime &timestamp,
                                   const QString &socketPath,
                                   const QString &request,
                                   const QString &response,
                                   const QString &status,
                                   int durationMs,
                                   const QString &tabTitle)
{
    const int index = m_entries.size();
    beginInsertRows(QModelIndex(), index, index);
    m_entries.push_back({timestamp, socketPath, request, response, status, durationMs, tabTitle});
    endInsertRows();
    emit countChanged();
    saveToDisk();
}

void RequestHistoryModel::loadFromDisk()
{
    const QString path = historyFilePath();
    QFile file(path);
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return;
    }

    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isArray()) {
        return;
    }

    const QJsonArray array = doc.array();
    QVector<Entry> loaded;
    loaded.reserve(array.size());

    for (const QJsonValue &value : array) {
        if (!value.isObject()) {
            continue;
        }
        const QJsonObject obj = value.toObject();
        Entry entry;
        entry.timestamp = QDateTime::fromString(obj.value("timestamp").toString(), Qt::ISODateWithMs);
        entry.socketPath = obj.value("socketPath").toString();
        entry.request = obj.value("request").toString();
        entry.response = obj.value("response").toString();
        entry.status = obj.value("status").toString();
        entry.durationMs = obj.value("durationMs").toInt();
        entry.tabTitle = obj.value("tabTitle").toString();
        loaded.push_back(entry);
    }

    if (loaded.isEmpty()) {
        return;
    }

    beginResetModel();
    m_entries = std::move(loaded);
    endResetModel();
    emit countChanged();
}

void RequestHistoryModel::saveToDisk() const
{
    QJsonArray array;

    for (const Entry &entry : m_entries) {
        QJsonObject obj;
        obj["timestamp"] = entry.timestamp.toString(Qt::ISODateWithMs);
        obj["socketPath"] = entry.socketPath;
        obj["request"] = entry.request;
        obj["response"] = entry.response;
        obj["status"] = entry.status;
        obj["durationMs"] = entry.durationMs;
        obj["tabTitle"] = entry.tabTitle;
        array.append(obj);
    }

    const QString path = historyFilePath();
    QDir dir(QFileInfo(path).absolutePath());
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return;
    }

    file.write(QJsonDocument(array).toJson(QJsonDocument::Compact));
}

QString RequestHistoryModel::historyFilePath() const
{
    const QString baseDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir(baseDir).filePath(QStringLiteral("history.json"));
}
