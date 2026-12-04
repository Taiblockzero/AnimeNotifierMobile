#include "authManager.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>

AuthManager::AuthManager(QObject *parent)
    : QObject(parent)
{
    loadSession();

    // If a refresh token was persisted from a previous run, renew the short-lived JWT on startup
    if (!refreshToken_.isEmpty()) {
        refreshSession();
    }
}

void AuthManager::login(const QString &email, const QString &password)
{
    if (isLoading_)
        return;

    setLoading(true);
    setErrorMessage(QString());

    QUrl url(supabaseUrl_ + QStringLiteral("/auth/v1/token?grant_type=password"));
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    request.setRawHeader("apikey", supabaseAnonKey_.toUtf8());

    QJsonObject payload;
    payload[QStringLiteral("email")] = email;
    payload[QStringLiteral("password")] = password;

    QNetworkReply *reply = network_.post(request,
                                         QJsonDocument(payload).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleAuthReply(reply); });
}

void AuthManager::refreshSession()
{
    if (refreshToken_.isEmpty() || isLoading_)
        return;

    setLoading(true);

    QUrl url(supabaseUrl_ + QStringLiteral("/auth/v1/token?grant_type=refresh_token"));
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    request.setRawHeader("apikey", supabaseAnonKey_.toUtf8());

    QJsonObject payload;
    payload[QStringLiteral("refresh_token")] = refreshToken_;

    QNetworkReply *reply = network_.post(request,
                                         QJsonDocument(payload).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleAuthReply(reply); });
}

void AuthManager::logout()
{
    const bool wasAuthenticated = isAuthenticated();

    accessToken_.clear();
    refreshToken_.clear();
    userId_.clear();

    QSettings settings(QStringLiteral("AnimeNotifier"), QStringLiteral("Mobile"));
    settings.remove(QStringLiteral("auth"));

    emit sessionChanged();
    if (wasAuthenticated != isAuthenticated())
        emit isAuthenticatedChanged();
}

void AuthManager::handleAuthReply(QNetworkReply *reply)
{
    reply->deleteLater();
    setLoading(false);

    const QByteArray rawData = reply->readAll();
    const QJsonDocument doc = QJsonDocument::fromJson(rawData);
    const QJsonObject obj = doc.object();

    if (reply->error() != QNetworkReply::NoError) {
        QString errMsg = obj.value(QStringLiteral("error_description")).toString();
        if (errMsg.isEmpty())
            errMsg = obj.value(QStringLiteral("msg")).toString();
        if (errMsg.isEmpty())
            errMsg = reply->errorString();

        // If a stored refresh token expired or was revoked, clear local session so user sees Login
        if (reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() == 400
            && !refreshToken_.isEmpty() && accessToken_.isEmpty()) {
            logout();
        }

        setErrorMessage(errMsg);
        return;
    }

    const QString accessToken = obj.value(QStringLiteral("access_token")).toString();
    const QString refreshToken = obj.value(QStringLiteral("refresh_token")).toString();
    const QString userId
        = obj.value(QStringLiteral("user")).toObject().value(QStringLiteral("id")).toString();

    if (accessToken.isEmpty() || userId.isEmpty()) {
        setErrorMessage(QStringLiteral("Invalid auth response from server."));
        return;
    }

    saveSession(accessToken, refreshToken, userId);
    emit loginSucceeded();
}

void AuthManager::saveSession(const QString &accessToken,
                              const QString &refreshToken,
                              const QString &userId)
{
    const bool wasAuthenticated = isAuthenticated();

    accessToken_ = accessToken;
    refreshToken_ = refreshToken;
    userId_ = userId;

    QSettings settings(QStringLiteral("AnimeNotifier"), QStringLiteral("Mobile"));
    settings.beginGroup(QStringLiteral("auth"));
    settings.setValue(QStringLiteral("access_token"), accessToken_);
    settings.setValue(QStringLiteral("refresh_token"), refreshToken_);
    settings.setValue(QStringLiteral("user_id"), userId_);
    settings.endGroup();

    emit sessionChanged();
    if (wasAuthenticated != isAuthenticated())
        emit isAuthenticatedChanged();
}

void AuthManager::loadSession()
{
    QSettings settings(QStringLiteral("AnimeNotifier"), QStringLiteral("Mobile"));
    settings.beginGroup(QStringLiteral("auth"));
    accessToken_ = settings.value(QStringLiteral("access_token")).toString();
    refreshToken_ = settings.value(QStringLiteral("refresh_token")).toString();
    userId_ = settings.value(QStringLiteral("user_id")).toString();
    settings.endGroup();
}

void AuthManager::setLoading(bool loading)
{
    if (isLoading_ == loading)
        return;
    isLoading_ = loading;
    emit isLoadingChanged();
}

void AuthManager::setErrorMessage(const QString &message)
{
    if (errorMessage_ == message)
        return;
    errorMessage_ = message;
    emit errorMessageChanged();
}