/*
 * SPDX-FileCopyrightText: 2019 Kai Uwe Broulik <kde@broulik.de>
 *
 * SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#pragma once

#include <KConfigWatcher>
#include <KPluginMetaData>
#include <KRunner/ResultsModel>
#include <KRunner/RunnerManager>

#include <qqmlregistration.h>

namespace Milou
{
// Lets QML tooling see the types of the model's runnerManager and singleRunnerMetaData.
struct RunnerManagerForeign {
    Q_GADGET
    QML_FOREIGN(KRunner::RunnerManager)
    QML_ANONYMOUS
};

struct PluginMetaDataForeign {
    Q_GADGET
    QML_FOREIGN(KPluginMetaData)
    QML_ANONYMOUS
};

class ResultsModel : public KRunner::ResultsModel
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QStringList favoriteIds READ favoriteIds WRITE setFavoriteIds NOTIFY favoriteIdsChanged RESET resetFavoriteIds)
public:
    explicit ResultsModel(QObject *parent = nullptr);

    void setFavoriteIds(const QStringList &ids)
    {
        m_favoritesExplicitlySet = true;
        KRunner::ResultsModel::setFavoriteIds(ids);
    }
    void resetFavoriteIds()
    {
        m_favoritesExplicitlySet = false;
        KRunner::ResultsModel::setFavoriteIds(m_configFavoriteIds);
    }

private:
    KConfigWatcher::Ptr m_configWatcher;
    QStringList m_configFavoriteIds;
    bool m_favoritesExplicitlySet = false;
};

} // namespace Milou
