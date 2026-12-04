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

    bool isAuthenticated() const { return !accessToken_.isEmpty() && !userId_.isEmpty(); }
    bool isLoading() const { return isLoading_; }
    QString errorMessage() const { return errorMessage_; }
    QString accessToken() const { return accessToken_; }
    QString userId() const { return userId_; }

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

    const QString supabaseUrl_ = QStringLiteral("https://jtatsxroqnhsseanelzh.supabase.co");
    const QString supabaseAnonKey_ = QStringLiteral(
        "sb_publishable_xUvNvFWCr_5i_ZmBvElbnQ_LAnryjCv");

    QNetworkAccessManager network_;
    QString accessToken_;
    QString refreshToken_;
    QString userId_;
    bool isLoading_ = false;
    QString errorMessage_;
};