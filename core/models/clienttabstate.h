#ifndef CLIENTTABSTATE_H
#define CLIENTTABSTATE_H

#include <QObject>

#include "../transport/unixsocketclient.h"

class ClientTabState : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle NOTIFY titleChanged)
    Q_PROPERTY(QString requestDraft READ requestDraft WRITE setRequestDraft NOTIFY requestDraftChanged)
    Q_PROPERTY(UnixSocketClient *client READ client CONSTANT)

public:
    explicit ClientTabState(QObject *parent = nullptr);

    QString title() const;
    void setTitle(const QString &title);

    QString requestDraft() const;
    void setRequestDraft(const QString &draft);

    UnixSocketClient *client();

signals:
    void titleChanged();
    void requestDraftChanged();

private:
    QString m_title;
    QString m_requestDraft;
    UnixSocketClient m_client;
};

#endif // CLIENTTABSTATE_H
