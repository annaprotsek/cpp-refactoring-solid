#include "../include/LeaderBoard.h"
#include "../include/ScoringSystems.h"
#include "../include/TieBreakers.h"

#include <algorithm>

Leaderboard::Leaderboard(std::list<Race> const& races)
    : m_scoring(std::make_shared<ClassicScoring>()),
      m_tieBreaker(std::make_shared<AlphabeticalTieBreaker>())
{
    for (Race const& race : races)
        m_races.push_back(std::make_shared<Race>(race));
}

Leaderboard::Leaderboard(std::vector<std::shared_ptr<const IRace>> races,
                         std::shared_ptr<const IScoringSystem> scoring,
                         std::shared_ptr<const ITieBreaker> tieBreaker)
    : m_races(std::move(races)), m_scoring(std::move(scoring)), m_tieBreaker(std::move(tieBreaker))
{}

std::vector<DriverStanding> Leaderboard::standings() const
{
    std::map<std::string, DriverStanding> table;
    for (auto const& race : m_races)
    {
        std::vector<std::string> order = race->finishingOrder();
        for (std::size_t position = 0; position < order.size(); ++position)
        {
            DriverStanding& entry = table[order[position]];
            entry.name = order[position];
            entry.points += m_scoring->pointsFor(position);
            if (position == 0)
                ++entry.wins;
        }
    }

    std::vector<DriverStanding> result;
    result.reserve(table.size());
    for (auto const& item : table)
        result.push_back(item.second);

    std::sort(result.begin(), result.end(),
              [this](DriverStanding const& a, DriverStanding const& b)
              {
                  if (a.points != b.points)
                      return a.points > b.points;
                  return m_tieBreaker->precedes(a, b);
              });
    return result;
}

std::map<std::string, int> Leaderboard::driverResults() const
{
    std::map<std::string, int> results;
    for (DriverStanding const& entry : standings())
        results[entry.name] = entry.points;
    return results;
}

std::list<std::string> Leaderboard::driverRankings() const
{
    std::list<std::string> ranking;
    for (DriverStanding const& entry : standings())
        ranking.push_back(entry.name);
    return ranking;
}
