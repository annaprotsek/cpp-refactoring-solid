#pragma once

#include <list>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "DriverStanding.h"
#include "IRace.h"
#include "IScoringSystem.h"
#include "ITieBreaker.h"
#include "Race.h"

class Leaderboard
{
public:
    // Сумісність із наявним кодом: ClassicScoring + алфавітний порядок за однакових балів.
    Leaderboard(std::list<Race> const& races);

    // Залежності передаються ззовні: можна підставити будь-які IRace, правила балів і tie-break.
    Leaderboard(std::vector<std::shared_ptr<const IRace>> races,
                std::shared_ptr<const IScoringSystem> scoring,
                std::shared_ptr<const ITieBreaker> tieBreaker);

    std::map<std::string, int> driverResults() const;
    std::list<std::string> driverRankings() const;
    std::vector<DriverStanding> standings() const;      // впорядкований рейтинг із балами та перемогами

private:
    std::vector<std::shared_ptr<const IRace>> m_races;
    std::shared_ptr<const IScoringSystem> m_scoring;
    std::shared_ptr<const ITieBreaker> m_tieBreaker;
};
