/*
   SPDX-FileCopyrightText: 2026 Arnaud Chirat <aci@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "localfileproviderlookupjob_p.h"

#include <QUrl>
#include <qfile.h>
#include <qfileinfo.h>
#include <qstandardpaths.h>

#include "kaccountautoconfig_debug.h"

using namespace Qt::StringLiterals;

LocalFileProviderLookupJob::LocalFileProviderLookupJob(const QString &email, QObject *parent)
    : LookupProviderJobBase(email, parent)
{
}

LocalFileProviderLookupJob::~LocalFileProviderLookupJob() = default;

void LocalFileProviderLookupJob::lookup()
{
    // configuration file should be in a isp directory according to the rfc
    const auto subPath = QString("/isp/"_L1 + m_emailDomain + ".xml"_L1);

    const auto dirs = QStandardPaths::standardLocations(QStandardPaths::ConfigLocation);
    for (const auto &dir : dirs) {
        if (lookupFile(dir + subPath) == NoError) {
            emitResult();
            return;
        }
    }
    setError(InvalidConfiguration);
    emitResult();
}

int LocalFileProviderLookupJob::lookupFile(const QString &path)
{
    qCDebug(KACCOUNTAUTOCONFIG_LOG) << "Looking Configuration into local file with path" << path;
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly)) {
        return InvalidConfiguration;
    }
    const auto data = parse(&file);
    if (!data) {
        qCWarning(KACCOUNTAUTOCONFIG_LOG) << "Configuration invalid for path" << path;
        return InvalidConfiguration;
    }
    m_configurationData = data.value();
    m_configurationSource = path;
    qCInfo(KACCOUNTAUTOCONFIG_LOG) << "Configuration found for path" << path;
    return NoError;
}
