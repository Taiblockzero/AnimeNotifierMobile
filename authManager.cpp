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
    if (!m_refreshToken.isEmpty()) {
        refreshSession();
    }
}

void AuthManager::login(const QString &email, const QString &password)
{
    if (m_isLoading)
        return;

    setLoading(true);
    setErrorMessage(QString());

    QUrl url(m_supabaseUrl + QStringLiteral("/auth/v1/token?grant_type=password"));
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    request.setRawHeader("apikey", m_supabaseAnonKey.toUtf8());

    QJsonObject payload;
    payload[QStringLiteral("email")] = email;
    payload[QStringLiteral("password")] = password;

    QNetworkReply *reply = m_network.post(request,
                                          QJsonDocument(payload).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleAuthReply(reply); });
}

void AuthManager::refreshSession()
{
    if (m_refreshToken.isEmpty() || m_isLoading)
        return;

    setLoading(true);

    QUrl url(m_supabaseUrl + QStringLiteral("/auth/v1/token?grant_type=refresh_token"));
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    request.setRawHeader("apikey", m_supabaseAnonKey.toUtf8());

    QJsonObject payload;
    payload[QStringLiteral("refresh_token")] = m_refreshToken;

    QNetworkReply *reply = m_network.post(request,
                                          QJsonDocument(payload).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleAuthReply(reply); });
}

void AuthManager::logout()
{
    const bool wasAuthenticated = isAuthenticated();

    m_accessToken.clear();
    m_refreshToken.clear();
    m_userId.clear();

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
            && !m_refreshToken.isEmpty() && m_accessToken.isEmpty()) {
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

    m_accessToken = accessToken;
    m_refreshToken = refreshToken;
    m_userId = userId;

    QSettings settings(QStringLiteral("AnimeNotifier"), QStringLiteral("Mobile"));
    settings.beginGroup(QStringLiteral("auth"));
    settings.setValue(QStringLiteral("access_token"), m_accessToken);
    settings.setValue(QStringLiteral("refresh_token"), m_refreshToken);
    settings.setValue(QStringLiteral("user_id"), m_userId);
    settings.endGroup();

    emit sessionChanged();
    if (wasAuthenticated != isAuthenticated())
        emit isAuthenticatedChanged();
}

void AuthManager::loadSession()
{
    QSettings settings(QStringLiteral("AnimeNotifier"), QStringLiteral("Mobile"));
    settings.beginGroup(QStringLiteral("auth"));
    m_accessToken = settings.value(QStringLiteral("access_token")).toString();
    m_refreshToken = settings.value(QStringLiteral("refresh_token")).toString();
    m_userId = settings.value(QStringLiteral("user_id")).toString();
    settings.endGroup();
}

void AuthManager::setLoading(bool loading)
{
    if (m_isLoading == loading)
        return;
    m_isLoading = loading;
    emit isLoadingChanged();
}

void AuthManager::setErrorMessage(const QString &message)
{
    if (m_errorMessage == message)
        return;
    m_errorMessage = message;
    emit errorMessageChanged();
}