#ifndef UNIXSOCKETSERVER_H
#define UNIXSOCKETSERVER_H

#include <QObject>
#include <QHash>
#include <QLocalServer>
#include <QLocalSocket>
#include <QStringList>

#include "serverrulesmodel.h"

class UnixSocketServer : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString socketDirectory READ socketDirectory WRITE setSocketDirectory NOTIFY socketDirectoryChanged)
    Q_PROPERTY(QString socketName READ socketName WRITE setSocketName NOTIFY socketNameChanged)
    Q_PROPERTY(QString socketPath READ socketPath NOTIFY socketPathChanged)
    Q_PROPERTY(bool running READ running NOTIFY runningChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)
    Q_PROPERTY(QString defaultResponse READ defaultResponse WRITE setDefaultResponse NOTIFY defaultResponseChanged)
    Q_PROPERTY(QStringList serverLog READ serverLog NOTIFY serverLogChanged)
    Q_PROPERTY(ServerRulesModel *rulesModel READ rulesModel CONSTANT)

public:
    explicit UnixSocketServer(QObject *parent = nullptr);
    ~UnixSocketServer() override;

    QString socketDirectory() const;
    void setSocketDirectory(const QString &directory);

    QString socketName() const;
    void setSocketName(const QString &name);

    QString socketPath() const;
    bool running() const;

    QString lastError() const;

    QString defaultResponse() const;
    void setDefaultResponse(const QString &response);

    QStringList serverLog() const;

    ServerRulesModel *rulesModel();

    Q_INVOKABLE void start();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void clearLog();

signals:
    void socketDirectoryChanged();
    void socketNameChanged();
    void socketPathChanged();
    void runningChanged();
    void lastErrorChanged();
    void defaultResponseChanged();
    void serverLogChanged();

private slots:
    void onNewConnection();
    void onClientReadyRead();
    void onClientDisconnected();
    void onClientError(QLocalSocket::LocalSocketError error);

private:
    void setLastError(const QString &error);
    void appendLog(const QString &entry);
    void processRequest(QLocalSocket *client, const QString &request);

    QLocalServer m_server;
    QHash<QLocalSocket *, QByteArray> m_clientBuffers;
    QString m_socketDirectory;
    QString m_socketName;
    QString m_lastError;
    QString m_defaultResponse;
    QStringList m_serverLog;
    ServerRulesModel m_rulesModel;
};

#endif // UNIXSOCKETSERVER_H
