#include "unixsocketserver.h"

#include <QDateTime>
#include <QDir>
#include <QFile>

UnixSocketServer::UnixSocketServer(QObject *parent)
    : QObject(parent)
    , m_socketDirectory(QStringLiteral("/tmp"))
    , m_socketName(QStringLiteral("unix_socket_demo"))
    , m_defaultResponse(QStringLiteral("NO_MATCH"))
{
    connect(&m_server, &QLocalServer::newConnection, this, &UnixSocketServer::onNewConnection);

    m_rulesModel.addRule(QStringLiteral("ping"), QStringLiteral("pong"));
}

UnixSocketServer::~UnixSocketServer()
{
    stop();
}

QString UnixSocketServer::socketDirectory() const
{
    return m_socketDirectory;
}

void UnixSocketServer::setSocketDirectory(const QString &directory)
{
    if (m_socketDirectory == directory) {
        return;
    }

    m_socketDirectory = directory;
    emit socketDirectoryChanged();
    emit socketPathChanged();
}

QString UnixSocketServer::socketName() const
{
    return m_socketName;
}

void UnixSocketServer::setSocketName(const QString &name)
{
    if (m_socketName == name) {
        return;
    }

    m_socketName = name;
    emit socketNameChanged();
    emit socketPathChanged();
}

QString UnixSocketServer::socketPath() const
{
    if (m_socketDirectory.trimmed().isEmpty() || m_socketName.trimmed().isEmpty()) {
        return QString();
    }

    return QDir(m_socketDirectory).filePath(m_socketName);
}

bool UnixSocketServer::running() const
{
    return m_server.isListening();
}

QString UnixSocketServer::lastError() const
{
    return m_lastError;
}

QString UnixSocketServer::defaultResponse() const
{
    return m_defaultResponse;
}

void UnixSocketServer::setDefaultResponse(const QString &response)
{
    if (m_defaultResponse == response) {
        return;
    }

    m_defaultResponse = response;
    emit defaultResponseChanged();
}

QStringList UnixSocketServer::serverLog() const
{
    return m_serverLog;
}

ServerRulesModel *UnixSocketServer::rulesModel()
{
    return &m_rulesModel;
}

void UnixSocketServer::start()
{
    if (running()) {
        return;
    }

    const QString directory = m_socketDirectory.trimmed();
    const QString name = m_socketName.trimmed();

    if (directory.isEmpty()) {
        setLastError(QStringLiteral("Socket directory is empty"));
        return;
    }

    if (name.isEmpty()) {
        setLastError(QStringLiteral("Socket name is empty"));
        return;
    }

    const QDir dir(directory);
    if (!dir.exists()) {
        setLastError(QStringLiteral("Socket directory does not exist"));
        return;
    }

    const QString path = dir.filePath(name);

    if (QFile::exists(path) && !QFile::remove(path)) {
        setLastError(QStringLiteral("Cannot remove existing socket file: ") + path);
        return;
    }

    if (!m_server.listen(path)) {
        setLastError(m_server.errorString());
        return;
    }

    setLastError(QString());
    appendLog(QStringLiteral("Server started on %1").arg(path));
    emit runningChanged();
}

void UnixSocketServer::stop()
{
    if (!running()) {
        return;
    }

    const auto clients = m_clientBuffers.keys();
    for (QLocalSocket *client : clients) {
        if (!client) {
            continue;
        }

        client->disconnect(this);
        client->disconnectFromServer();
        client->deleteLater();
    }
    m_clientBuffers.clear();

    const QString path = m_server.fullServerName();
    m_server.close();
    if (!path.isEmpty()) {
        QLocalServer::removeServer(path);
    }

    appendLog(QStringLiteral("Server stopped"));
    emit runningChanged();
}

void UnixSocketServer::clearLog()
{
    if (m_serverLog.isEmpty()) {
        return;
    }

    m_serverLog.clear();
    emit serverLogChanged();
}

void UnixSocketServer::onNewConnection()
{
    while (m_server.hasPendingConnections()) {
        QLocalSocket *client = m_server.nextPendingConnection();
        if (!client) {
            continue;
        }

        m_clientBuffers.insert(client, QByteArray());

        connect(client, &QLocalSocket::readyRead, this, &UnixSocketServer::onClientReadyRead);
        connect(client, &QLocalSocket::disconnected, this, &UnixSocketServer::onClientDisconnected);
        connect(client, &QLocalSocket::errorOccurred, this, &UnixSocketServer::onClientError);

        appendLog(QStringLiteral("Client connected"));
    }
}

void UnixSocketServer::onClientReadyRead()
{
    QLocalSocket *client = qobject_cast<QLocalSocket *>(sender());
    if (!client || !m_clientBuffers.contains(client)) {
        return;
    }

    QByteArray &buffer = m_clientBuffers[client];
    buffer.append(client->readAll());

    while (true) {
        const int newlineIndex = buffer.indexOf('\n');
        if (newlineIndex < 0) {
            break;
        }

        QByteArray requestData = buffer.left(newlineIndex);
        buffer.remove(0, newlineIndex + 1);

        if (!requestData.isEmpty() && requestData.endsWith('\r')) {
            requestData.chop(1);
        }

        processRequest(client, QString::fromUtf8(requestData));
    }
}

void UnixSocketServer::onClientDisconnected()
{
    QLocalSocket *client = qobject_cast<QLocalSocket *>(sender());
    if (!client) {
        return;
    }

    m_clientBuffers.remove(client);
    appendLog(QStringLiteral("Client disconnected"));
    client->deleteLater();
}

void UnixSocketServer::onClientError(QLocalSocket::LocalSocketError)
{
    QLocalSocket *client = qobject_cast<QLocalSocket *>(sender());
    if (!client) {
        return;
    }

    appendLog(QStringLiteral("Client error: %1").arg(client->errorString()));
}

void UnixSocketServer::setLastError(const QString &error)
{
    if (m_lastError == error) {
        return;
    }

    m_lastError = error;
    emit lastErrorChanged();
}

void UnixSocketServer::appendLog(const QString &entry)
{
    const QString timestamp = QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss.zzz"));
    m_serverLog.append(QStringLiteral("[%1] %2").arg(timestamp, entry));
    emit serverLogChanged();
}

void UnixSocketServer::processRequest(QLocalSocket *client, const QString &request)
{
    QString response = m_rulesModel.responseForRequest(request);
    const bool matchedByRule = !response.isEmpty();

    if (!matchedByRule) {
        response = m_defaultResponse;
    }

    QByteArray payload = response.toUtf8();
    payload.append('\n');
    client->write(payload);
    client->flush();

    appendLog(QStringLiteral("Request: \"%1\" -> Response: \"%2\" (%3)")
                      .arg(request, response, matchedByRule ? QStringLiteral("rule") : QStringLiteral("default")));
}
