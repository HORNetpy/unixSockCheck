#ifndef THEMEMANAGER_H
#define THEMEMANAGER_H

#include <QObject>
#include <QColor>

class ThemeManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool darkMode READ darkMode WRITE setDarkMode NOTIFY darkModeChanged)
    Q_PROPERTY(QColor windowBackground READ windowBackground NOTIFY themeChanged)
    Q_PROPERTY(QColor panelBackground READ panelBackground NOTIFY themeChanged)
    Q_PROPERTY(QColor cardBackground READ cardBackground NOTIFY themeChanged)
    Q_PROPERTY(QColor borderColor READ borderColor NOTIFY themeChanged)
    Q_PROPERTY(QColor textPrimary READ textPrimary NOTIFY themeChanged)
    Q_PROPERTY(QColor textSecondary READ textSecondary NOTIFY themeChanged)
    Q_PROPERTY(QColor accentColor READ accentColor NOTIFY themeChanged)
    Q_PROPERTY(QColor successColor READ successColor NOTIFY themeChanged)
    Q_PROPERTY(QColor errorColor READ errorColor NOTIFY themeChanged)

public:
    explicit ThemeManager(QObject *parent = nullptr);

    bool darkMode() const;
    void setDarkMode(bool value);

    QColor windowBackground() const;
    QColor panelBackground() const;
    QColor cardBackground() const;
    QColor borderColor() const;
    QColor textPrimary() const;
    QColor textSecondary() const;
    QColor accentColor() const;
    QColor successColor() const;
    QColor errorColor() const;

    Q_INVOKABLE void toggleTheme();

signals:
    void darkModeChanged();
    void themeChanged();

private:
    bool m_darkMode = false;
};

#endif // THEMEMANAGER_H
