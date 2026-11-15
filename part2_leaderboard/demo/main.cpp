#include <iomanip>
#include <iostream>
#include <memory>

#include "Driver.h"
#include "LeaderBoard.h"
#include "Race.h"
#include "ScoringSystems.h"
#include "SelfDrivingCar.h"
#include "TieBreakers.h"

namespace
{
void print(const char* title, Leaderboard const& board)
{
    std::cout << "--- " << title << " ---\n";
    int place = 1;
    for (auto const& entry : board.standings())
        std::cout << std::setw(2) << place++ << ". " << std::left << std::setw(36) << entry.name << std::right
                  << std::setw(4) << entry.points << " pts, wins: " << entry.wins << '\n';
    std::cout << '\n';
}
}

int main()
{
    auto hamilton = std::make_shared<Driver>("Lewis Hamilton", "UK");
    auto verstappen = std::make_shared<Driver>("Max Verstappen", "NL");
    auto leclerc = std::make_shared<Driver>("Charles Leclerc", "MC");
    auto alonso = std::make_shared<Driver>("Fernando Alonso", "ES");
    auto waymo = std::make_shared<SelfDrivingCar>("AI-1.0", "Waymo");

    auto monza = std::make_shared<Race>("Monza", Race::ParticipantList{verstappen, hamilton, waymo, leclerc, alonso});
    auto spa = std::make_shared<Race>("Spa", Race::ParticipantList{hamilton, waymo, verstappen, alonso, leclerc});
    auto suzuka = std::make_shared<Race>("Suzuka", Race::ParticipantList{waymo, leclerc, alonso, hamilton, verstappen});
    std::vector<std::shared_ptr<const IRace>> races = {monza, spa, suzuka};

    std::cout << "=== Legacy API (unchanged for existing client code) ===\n";
    Leaderboard legacy(std::list<Race>{Race("Legacy race", std::list<Driver>{*verstappen, *hamilton, *leclerc})});
    for (auto const& name : legacy.driverRankings())
        std::cout << name << " : " << legacy.driverResults()[name] << '\n';

    std::cout << "\n=== Extended API ===\n";
    print("Classic scoring (25/18/15), alphabetical tie-break",
          Leaderboard(races, std::make_shared<ClassicScoring>(), std::make_shared<AlphabeticalTieBreaker>()));
    print("Formula One scoring (top 10), most wins tie-break",
          Leaderboard(races, std::make_shared<FormulaOneScoring>(), std::make_shared<MostWinsTieBreaker>()));
    return 0;
}
