#pragma once

#include <QNetworkAccessManager>
#include <QObject>
#include <QSettings>
#include <QString>

class AuthManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isAuthenticated READ isAuthenticated NOTIFY isAuthenticatedChanged)
    Q_PROPERTY(bool isLoading READ isLoading NOTIFY isLoadingChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
    Q_PROPERTY(QString accessToken READ accessToken NOTIFY sessionChanged)
    Q_PROPERTY(QString userId READ userId NOTIFY sessionChanged)

public:
    explicit AuthManager(QObject *parent = nullptr);

    bool isAuthenticated() const { return !m_accessToken.isEmpty() && !m_userId.isEmpty(); }
    bool isLoading() const { return m_isLoading; }
    QString errorMessage() const { return m_errorMessage; }
    QString accessToken() const { return m_accessToken; }
    QString userId() const { return m_userId; }

    Q_INVOKABLE void login(const QString &email, const QString &password);
    Q_INVOKABLE void refreshSession();
    Q_INVOKABLE void logout();

signals:
    void isAuthenticatedChanged();
    void isLoadingChanged();
    void errorMessageChanged();
    void sessionChanged();
    void loginSucceeded();

private:
    void setLoading(bool loading);
    void setErrorMessage(const QString &message);
    void handleAuthReply(QNetworkReply *reply);
    void saveSession(const QString &accessToken, const QString &refreshToken, const QString &userId);
    void loadSession();

    // Replace with your Supabase URL and Publishable (anon) key
    const QString m_supabaseUrl = QStringLiteral("https://<YOUR_PROJECT_REF>.supabase.co");
    const QString m_supabaseAnonKey = QStringLiteral("<YOUR_SUPABASE_PUBLISHABLE_KEY>");

    QNetworkAccessManager m_network;
    QString m_accessToken;
    QString m_refreshToken;
    QString m_userId;
    bool m_isLoading = false;
    QString m_errorMessage;
};