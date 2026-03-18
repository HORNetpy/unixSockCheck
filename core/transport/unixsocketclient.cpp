#include "unixsocketclient.h"

#include <QDateTime>

UnixSocketClient::UnixSocketClient(QObject *parent)
    : QObject(parent)
{
    m_responseTimer.setInterval(3000);
    m_responseTimer.setSingleShot(true);

    connect(&m_socket, &QLocalSocket::connected, this, &UnixSocketClient::onConnected);
    connect(&m_socket, &QLocalSocket::disconnected, this, &UnixSocketClient::onDisconnected);
    connect(&m_socket, &QLocalSocket::readyRead, this, &UnixSocketClient::onReadyRead);
    connect(&m_socket,
            &QLocalSocket::errorOccurred,
            this,
            &UnixSocketClient::onError);

    connect(&m_responseTimer, &QTimer::timeout, this, &UnixSocketClient::onResponseTimeout);
}

QString UnixSocketClient::socketPath() const
{
    return m_socketPath;
}

void UnixSocketClient::setSocketPath(const QString &path)
{
    if (m_socketPath == path) {
        return;
    }

    m_socketPath = path;
    emit socketPathChanged();
}

bool UnixSocketClient::connected() const
{
    return m_socket.state() == QLocalSocket::ConnectedState;
}

QString UnixSocketClient::lastError() const
{
    return m_lastError;
}

QString UnixSocketClient::lastResponse() const
{
    return m_lastResponse;
}

void UnixSocketClient::connectToServer()
{
    if (m_socketPath.trimmed().isEmpty()) {
        setLastError(QStringLiteral("Socket path is empty"));
        return;
    }

    if (connected()) {
        setLastError(QString());
        return;
    }

    m_socket.connectToServer(m_socketPath, QIODevice::ReadWrite);
}

void UnixSocketClient::disconnectFromServer()
{
    m_responseTimer.stop();
    m_waitingForResponse = false;
    m_socket.disconnectFromServer();
}

void UnixSocketClient::send(const QString &text)
{
    if (!connected()) {
        const QString error = QStringLiteral("Not connected to server");
        setLastError(error);
        failRequest(text, error, 0);
        return;
    }

    const QString payload = text;
    if (payload.isEmpty()) {
        const QString error = QStringLiteral("Request is empty");
        setLastError(error);
        failRequest(payload, error, 0);
        return;
    }

    m_lastRequest = payload;
    m_readBuffer.clear();
    m_waitingForResponse = true;
    m_requestStartMs = QDateTime::currentMSecsSinceEpoch();

    emit requestStarted(m_lastRequest);

    QByteArray data = payload.toUtf8();
    data.append('\n');

    const qint64 written = m_socket.write(data);
    if (written < 0) {
        m_waitingForResponse = false;
        const QString error = m_socket.errorString();
        setLastError(error);
        failRequest(m_lastRequest, error, 0);
        return;
    }

    if (!m_socket.flush()) {
        m_waitingForResponse = false;
        const QString error = m_socket.errorString();
        setLastError(error);
        failRequest(m_lastRequest, error, 0);
        return;
    }

    m_responseTimer.start();
    setLastError(QString());
}

void UnixSocketClient::onConnected()
{
    emit connectedChanged();
    setLastError(QString());
}

void UnixSocketClient::onDisconnected()
{
    m_responseTimer.stop();
    m_waitingForResponse = false;
    emit connectedChanged();
}

void UnixSocketClient::onReadyRead()
{
    m_readBuffer.append(m_socket.readAll());

    if (!m_waitingForResponse) {
        return;
    }

    const int newlineIndex = m_readBuffer.indexOf('\n');
    if (newlineIndex < 0) {
        return;
    }

    const QByteArray responseData = m_readBuffer.left(newlineIndex);
    m_readBuffer.remove(0, newlineIndex + 1);

    m_waitingForResponse = false;
    m_responseTimer.stop();

    const QString response = QString::fromUtf8(responseData);
    setLastResponse(response);

    const qint64 durationMs = QDateTime::currentMSecsSinceEpoch() - m_requestStartMs;
    emit responseReceived(m_lastRequest, response, static_cast<int>(durationMs));
}

void UnixSocketClient::onError(QLocalSocket::LocalSocketError)
{
    const QString error = m_socket.errorString();
    setLastError(error);

    if (m_waitingForResponse) {
        m_waitingForResponse = false;
        const qint64 durationMs = QDateTime::currentMSecsSinceEpoch() - m_requestStartMs;
        failRequest(m_lastRequest, error, static_cast<int>(durationMs));
    }
}

void UnixSocketClient::onResponseTimeout()
{
    if (!m_waitingForResponse) {
        return;
    }

    m_waitingForResponse = false;
    const QString error = QStringLiteral("Response timeout (3000 ms)");
    setLastError(error);
    const qint64 durationMs = QDateTime::currentMSecsSinceEpoch() - m_requestStartMs;
    failRequest(m_lastRequest, error, static_cast<int>(durationMs));
}

void UnixSocketClient::setLastError(const QString &error)
{
    if (m_lastError == error) {
        return;
    }

    m_lastError = error;
    emit lastErrorChanged();
}

void UnixSocketClient::setLastResponse(const QString &response)
{
    if (m_lastResponse == response) {
        return;
    }

    m_lastResponse = response;
    emit lastResponseChanged();
}

void UnixSocketClient::failRequest(const QString &request, const QString &error, int durationMs)
{
    if (request.isEmpty()) {
        return;
    }

    emit requestFailed(request, error, durationMs);
}
