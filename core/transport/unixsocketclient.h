#ifndef UNIXSOCKETCLIENT_H
#define UNIXSOCKETCLIENT_H

#include <QObject>
#include <QLocalSocket>
#include <QTimer>

class UnixSocketClient : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString socketPath READ socketPath WRITE setSocketPath NOTIFY socketPathChanged)
    Q_PROPERTY(bool connected READ connected NOTIFY connectedChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)
    Q_PROPERTY(QString lastResponse READ lastResponse NOTIFY lastResponseChanged)

public:
    explicit UnixSocketClient(QObject *parent = nullptr);

    QString socketPath() const;
    void setSocketPath(const QString &path);

    bool connected() const;
    QString lastError() const;
    QString lastResponse() const;

    Q_INVOKABLE void connectToServer();
    Q_INVOKABLE void disconnectFromServer();
    Q_INVOKABLE void send(const QString &text);

signals:
    void socketPathChanged();
    void connectedChanged();
    void lastErrorChanged();
    void lastResponseChanged();
    void requestStarted(const QString &request);
    void responseReceived(const QString &request, const QString &response, int durationMs);
    void requestFailed(const QString &request, const QString &error, int durationMs);

private slots:
    void onConnected();
    void onDisconnected();
    void onReadyRead();
    void onError(QLocalSocket::LocalSocketError error);
    void onResponseTimeout();

private:
    void setLastError(const QString &error);
    void setLastResponse(const QString &response);
    void failRequest(const QString &request, const QString &error, int durationMs);

    QLocalSocket m_socket;
    QTimer m_responseTimer;
    QString m_socketPath;
    QString m_lastError;
    QString m_lastResponse;
    QString m_lastRequest;
    QByteArray m_readBuffer;
    bool m_waitingForResponse = false;
    qint64 m_requestStartMs = 0;
};

#endif // UNIXSOCKETCLIENT_H
