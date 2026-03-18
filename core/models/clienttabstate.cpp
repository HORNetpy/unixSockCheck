#include "clienttabstate.h"

ClientTabState::ClientTabState(QObject *parent)
    : QObject(parent)
{
}

QString ClientTabState::title() const
{
    return m_title;
}

void ClientTabState::setTitle(const QString &title)
{
    if (m_title == title) {
        return;
    }

    m_title = title;
    emit titleChanged();
}

QString ClientTabState::requestDraft() const
{
    return m_requestDraft;
}

void ClientTabState::setRequestDraft(const QString &draft)
{
    if (m_requestDraft == draft) {
        return;
    }

    m_requestDraft = draft;
    emit requestDraftChanged();
}

UnixSocketClient *ClientTabState::client()
{
    return &m_client;
}
