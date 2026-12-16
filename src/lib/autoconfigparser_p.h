/*
    SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include <QHash>
#include <QList>
#include <QMetaType>
#include <QString>
#include <QUrl>

#include <optional>

class QIODevice;

class QDebug;
namespace AutoConfigParser
{
struct Documentation {
    QUrl url;
    QHash<QString, QString> descriptionByLanguage;

    bool operator==(const Documentation &other) const = default;
};

struct Authentication {
    QString system;
    QString method;

    bool operator==(const Authentication &other) const = default;
};

struct Server {
    QString type;
    QUrl url;
    QList<Authentication> authentications;
    QString username;
    QString hostname;
    int port = 0;
    QString socketType;

    bool operator==(const Server &other) const = default;
};

struct Domain {
    QString purpose;
    QString path;

    bool operator==(const Domain &other) const = default;
};

struct OAuth2 {
    QUrl authURL;
    QUrl tokenURL;
    QString issuer;
    QString scope;
    QString clientID;
    QString clientSecret;

    bool operator==(const OAuth2 &other) const = default;
};

struct EmailProvider {
    QString id;

    QList<Domain> domains;
    QString displayName;
    QString displayShortName;

    QList<Documentation> documentations;

    bool operator==(const EmailProvider &other) const = default;
};

struct ClientConfig {
    QString version;
    EmailProvider emailProvider;
    QList<Server> servers;
    OAuth2 oAuth2;
    QUrl clientConfigUpdate;

    bool operator==(const ClientConfig &other) const = default;
};

std::optional<ClientConfig> parse(QIODevice *doc);
};

Q_DECLARE_METATYPE(AutoConfigParser::ClientConfig)
QDebug operator<<(QDebug debug, const AutoConfigParser::Documentation &documentation);
QDebug operator<<(QDebug debug, const AutoConfigParser::Authentication &authentication);
QDebug operator<<(QDebug debug, const AutoConfigParser::Server &server);
QDebug operator<<(QDebug debug, const AutoConfigParser::Domain &domain);
QDebug operator<<(QDebug debug, const AutoConfigParser::OAuth2 &oAuth2);
QDebug operator<<(QDebug debug, const AutoConfigParser::EmailProvider &emailProvider);
QDebug operator<<(QDebug debug, const AutoConfigParser::ClientConfig &clientConfig);
