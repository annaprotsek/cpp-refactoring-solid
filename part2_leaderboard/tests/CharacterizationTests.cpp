// Характеризаційні тести: фіксують ПОВЕДІНКУ початкового коду через його публічний інтерфейс.
// Той самий файл збирається двічі: проти оригіналу (CharacterizationOriginal)
// і проти рефакторингу (CharacterizationRefactored). Обидва набори мають бути «зеленими».
#include <gtest/gtest.h>

#include <list>
#include <map>
#include <string>

#include "Driver.h"
#include "LeaderBoard.h"
#include "Race.h"
#include "SelfDrivingCar.h"

namespace
{
Driver const hamilton("Lewis Hamilton", "UK");
Driver const verstappen("Max Verstappen", "NL");
Driver const leclerc("Charles Leclerc", "MC");
Driver const alonso("Fernando Alonso", "ES");

Race race1() { return Race("Monza", {verstappen, hamilton, leclerc}); }
Race race2() { return Race("Spa", {hamilton, leclerc, verstappen}); }
}

TEST(Characterization, PositionsAndPointsFollow25_18_15)
{
    Race race = race1();
    EXPECT_EQ(race.position(verstappen), 0);
    EXPECT_EQ(race.position(hamilton), 1);
    EXPECT_EQ(race.position(leclerc), 2);
    EXPECT_EQ(race.getPoints(verstappen), 25);
    EXPECT_EQ(race.getPoints(hamilton), 18);
    EXPECT_EQ(race.getPoints(leclerc), 15);
}

TEST(Characterization, RaceReportsNameAndDriverNames)
{
    Race race = race1();
    EXPECT_EQ(race.toString(), "Monza");
    EXPECT_EQ(race.getDriverName(hamilton), "Lewis Hamilton");
}

TEST(Characterization, ResultsKeepFinishingOrder)
{
    Race race = race1();
    std::list<Driver> results = race.getResults();
    ASSERT_EQ(results.size(), 3u);
    EXPECT_EQ(results.front().getName(), "Max Verstappen");
    EXPECT_EQ(results.back().getName(), "Charles Leclerc");
}

TEST(Characterization, SingleRaceResults)
{
    Leaderboard board({race1()});
    std::map<std::string, int> results = board.driverResults();
    EXPECT_EQ(results["Max Verstappen"], 25);
    EXPECT_EQ(results["Lewis Hamilton"], 18);
    EXPECT_EQ(results["Charles Leclerc"], 15);
}

TEST(Characterization, PointsAccumulateAcrossRaces)
{
    Leaderboard board({race1(), race2()});
    std::map<std::string, int> results = board.driverResults();
    EXPECT_EQ(results["Lewis Hamilton"], 18 + 25);
    EXPECT_EQ(results["Max Verstappen"], 25 + 15);
    EXPECT_EQ(results["Charles Leclerc"], 15 + 18);
}

TEST(Characterization, RankingIsSortedByPointsDescending)
{
    Leaderboard board({race1(), race2()});
    std::list<std::string> ranking = board.driverRankings();
    std::list<std::string> expected = {"Lewis Hamilton", "Max Verstappen", "Charles Leclerc"};
    EXPECT_EQ(ranking, expected);
}

TEST(Characterization, EqualPointsAreOrderedAlphabetically)
{
    // Лише один заїзд, але двоє мають однакову кількість балів у двох заїздах.
    Race a("A", {hamilton, verstappen});          // H 25, V 18
    Race b("B", {verstappen, hamilton});          // V 25, H 18
    Leaderboard board({a, b});
    std::list<std::string> expected = {"Lewis Hamilton", "Max Verstappen"};
    EXPECT_EQ(board.driverRankings(), expected);
}

TEST(Characterization, EmptyLeaderboardHasNoResults)
{
    Leaderboard board((std::list<Race>()));
    EXPECT_TRUE(board.driverResults().empty());
    EXPECT_TRUE(board.driverRankings().empty());
}

TEST(Characterization, DriversWithSameNameAreMergedByName)
{
    Driver sameNameOtherCountry("Lewis Hamilton", "US");
    Race a("A", {hamilton});
    Race b("B", {sameNameOtherCountry});
    Leaderboard board({a, b});
    EXPECT_EQ(board.driverResults()["Lewis Hamilton"], 50);
}

// Задокументована вада початкового коду: SelfDrivingCar, переданий у list<Driver> за значенням,
// «зрізається» до Driver, тому в рейтингу фігурує просто версія алгоритму.
TEST(Characterization, SelfDrivingCarPassedByValueIsSlicedToDriver)
{
    SelfDrivingCar car("AI-1.0", "Waymo");
    Race race("Night race", {hamilton, car});
    Leaderboard board({race});
    std::map<std::string, int> results = board.driverResults();
    EXPECT_EQ(results["AI-1.0"], 18);
    EXPECT_EQ(results.count("Self Driving Car - Waymo (AI-1.0)"), 0u);
}

TEST(Characterization, ThreeDriversInRaceAreEnough)
{
    Race race("Short", {alonso, hamilton});
    Leaderboard board({race});
    EXPECT_EQ(board.driverResults().size(), 2u);
}
