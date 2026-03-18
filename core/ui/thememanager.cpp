#include "thememanager.h"

#include <QSettings>

ThemeManager::ThemeManager(QObject *parent)
    : QObject(parent)
{
    QSettings settings;
    m_darkMode = settings.value(QStringLiteral("ui/darkMode"), false).toBool();
}

bool ThemeManager::darkMode() const
{
    return m_darkMode;
}

void ThemeManager::setDarkMode(bool value)
{
    if (m_darkMode == value) {
        return;
    }

    m_darkMode = value;
    QSettings settings;
    settings.setValue(QStringLiteral("ui/darkMode"), m_darkMode);
    emit darkModeChanged();
    emit themeChanged();
}

QColor ThemeManager::windowBackground() const
{
    return m_darkMode ? QColor("#2B2B2B") : QColor("#F3F3F3");
}

QColor ThemeManager::panelBackground() const
{
    return m_darkMode ? QColor("#3C3F41") : QColor("#FFFFFF");
}

QColor ThemeManager::cardBackground() const
{
    return m_darkMode ? QColor("#45494A") : QColor("#FBFBFB");
}

QColor ThemeManager::borderColor() const
{
    return m_darkMode ? QColor("#55595C") : QColor("#D8D8D8");
}

QColor ThemeManager::textPrimary() const
{
    return m_darkMode ? QColor("#A9B7C6") : QColor("#1F1F1F");
}

QColor ThemeManager::textSecondary() const
{
    return m_darkMode ? QColor("#808A93") : QColor("#616161");
}

QColor ThemeManager::accentColor() const
{
    return m_darkMode ? QColor("#589DF6") : QColor("#1976D2");
}

QColor ThemeManager::successColor() const
{
    return m_darkMode ? QColor("#6A8759") : QColor("#2E7D32");
}

QColor ThemeManager::errorColor() const
{
    return m_darkMode ? QColor("#CC6666") : QColor("#C62828");
}

void ThemeManager::toggleTheme()
{
    setDarkMode(!m_darkMode);
}
