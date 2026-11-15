// Тести нової поведінки та незалежного тестування Leaderboard.
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>

#include "Driver.h"
#include "IRace.h"
#include "LeaderBoard.h"
#include "Race.h"
#include "ScoringSystems.h"
#include "SelfDrivingCar.h"
#include "TieBreakers.h"

using ::testing::Return;
using ::testing::ReturnRef;

namespace
{
// ---- тестові двійники: Leaderboard тестується БЕЗ Race та Driver ----
class FakeRace : public IRace
{
public:
    FakeRace(std::string name, std::vector<std::string> order) : m_name(std::move(name)), m_order(std::move(order)) {}
    std::string const& name() const override { return m_name; }
    std::vector<std::string> finishingOrder() const override { return m_order; }
private:
    std::string m_name;
    std::vector<std::string> m_order;
};

class MockScoring : public IScoringSystem
{
public:
    MOCK_METHOD(int, pointsFor, (std::size_t), (const, override));
};

std::shared_ptr<const IRace> fake(std::string name, std::vector<std::string> order)
{
    return std::make_shared<FakeRace>(std::move(name), std::move(order));
}

Leaderboard makeBoard(std::vector<std::shared_ptr<const IRace>> races,
                      std::shared_ptr<const IScoringSystem> scoring = std::make_shared<ClassicScoring>(),
                      std::shared_ptr<const ITieBreaker> tie = std::make_shared<AlphabeticalTieBreaker>())
{
    return Leaderboard(std::move(races), std::move(scoring), std::move(tie));
}
}

// ---------------- SelfDrivingCar / поліморфізм (виправлення зрізання) ----------------
TEST(Refactored, DriverDisplayNameIsNameForHumans)
{
    Driver driver("Lewis Hamilton", "UK");
    EXPECT_EQ(driver.getDisplayName(), "Lewis Hamilton");
}

TEST(Refactored, SelfDrivingCarHasDescriptiveDisplayName)
{
    SelfDrivingCar car("AI-1.0", "Waymo");
    EXPECT_EQ(car.getDisplayName(), "Self Driving Car - Waymo (AI-1.0)");
    car.setAlgorithmVersion("AI-2.0");
    EXPECT_EQ(car.getDisplayName(), "Self Driving Car - Waymo (AI-2.0)");
}

TEST(Refactored, PolymorphicParticipantsKeepTheirDisplayNameInRace)
{
    auto human = std::make_shared<Driver>("Lewis Hamilton", "UK");
    auto car = std::make_shared<SelfDrivingCar>("AI-1.0", "Waymo");
    Race race("Night race", Race::ParticipantList{human, car});

    EXPECT_EQ(race.getDriverName(*car), "Self Driving Car - Waymo (AI-1.0)");
    std::vector<std::string> expected = {"Lewis Hamilton", "Self Driving Car - Waymo (AI-1.0)"};
    EXPECT_EQ(race.finishingOrder(), expected);
}

TEST(Refactored, LeaderboardShowsSelfDrivingCarUnderDescriptiveName)
{
    auto human = std::make_shared<Driver>("Lewis Hamilton", "UK");
    auto car = std::make_shared<SelfDrivingCar>("AI-1.0", "Waymo");
    auto race = std::make_shared<Race>("Night race", Race::ParticipantList{car, human});
    Leaderboard board = makeBoard({race});

    auto results = board.driverResults();
    EXPECT_EQ(results["Self Driving Car - Waymo (AI-1.0)"], 25);
    EXPECT_EQ(results["Lewis Hamilton"], 18);
}

// ---------------- виправлені дефекти початкового коду ----------------
TEST(Refactored, DriversBeyondScoredPositionsGetZeroPoints)
{
    // В оригіналі 4-й учасник викликав вихід за межі масиву POINTS (UB).
    Race race("Big race", std::list<Driver>{Driver("A", "X"), Driver("B", "X"), Driver("C", "X"), Driver("D", "X")});
    EXPECT_EQ(race.getPoints(Driver("D", "X")), 0);
    Leaderboard board(std::list<Race>{race});
    EXPECT_EQ(board.driverResults()["D"], 0);
}

TEST(Refactored, UnknownDriverIsNotInRace)
{
    Race race("R", std::list<Driver>{Driver("A", "X")});
    EXPECT_EQ(race.position(Driver("Z", "X")), -1);
    EXPECT_EQ(race.getPoints(Driver("Z", "X")), 0);
    EXPECT_EQ(race.getDriverName(Driver("Z", "X")), "");
}

// ---------------- Leaderboard незалежно від Race ----------------
TEST(LeaderboardIsolated, AccumulatesPointsFromAnyRaceImplementation)
{
    Leaderboard board = makeBoard({fake("r1", {"Anna", "Bob", "Cat"}), fake("r2", {"Bob", "Anna"})});
    auto results = board.driverResults();
    EXPECT_EQ(results["Anna"], 25 + 18);
    EXPECT_EQ(results["Bob"], 18 + 25);
    EXPECT_EQ(results["Cat"], 15);
}

TEST(LeaderboardIsolated, UsesInjectedScoringSystem)
{
    auto scoring = std::make_shared<MockScoring>();
    EXPECT_CALL(*scoring, pointsFor(0)).WillRepeatedly(Return(100));
    EXPECT_CALL(*scoring, pointsFor(1)).WillRepeatedly(Return(7));

    Leaderboard board = makeBoard({fake("r1", {"Anna", "Bob"})}, scoring);
    auto results = board.driverResults();
    EXPECT_EQ(results["Anna"], 100);
    EXPECT_EQ(results["Bob"], 7);
}

TEST(LeaderboardIsolated, EmptyInputGivesEmptyRanking)
{
    Leaderboard board = makeBoard({});
    EXPECT_TRUE(board.driverRankings().empty());
}

// ---------------- Індивідуальне розширення ----------------
TEST(Extension, FormulaOneScoringGivesPointsToTopTen)
{
    FormulaOneScoring scoring;
    EXPECT_EQ(scoring.pointsFor(0), 25);
    EXPECT_EQ(scoring.pointsFor(3), 12);
    EXPECT_EQ(scoring.pointsFor(9), 1);
    EXPECT_EQ(scoring.pointsFor(10), 0);
}

TEST(Extension, FormulaOneScoringInLeaderboard)
{
    Leaderboard board = makeBoard({fake("r1", {"A", "B", "C", "D", "E"})}, std::make_shared<FormulaOneScoring>());
    auto results = board.driverResults();
    EXPECT_EQ(results["D"], 12);
    EXPECT_EQ(results["E"], 10);
}

TEST(Extension, ClassicScoringStopsAfterThirdPlace)
{
    ClassicScoring scoring;
    EXPECT_EQ(scoring.pointsFor(2), 15);
    EXPECT_EQ(scoring.pointsFor(3), 0);
}

namespace
{
// Zed: 10 + 2 = 12 (1 перемога); Alice: 6 + 6 = 12 (0 перемог).
std::vector<std::shared_ptr<const IRace>> tiedRaces()
{
    return {fake("r1", {"Zed", "Alice"}), fake("r2", {"Bob", "Alice", "Cat", "Zed"})};
}
}

TEST(Extension, TieIsBrokenAlphabeticallyByDefault)
{
    Leaderboard board = makeBoard(tiedRaces(), std::make_shared<TableScoring>(std::vector<int>{10, 6, 4, 2}));
    std::list<std::string> expected = {"Alice", "Zed", "Bob", "Cat"};
    EXPECT_EQ(board.driverRankings(), expected);
}

TEST(Extension, MostWinsTieBreakerPlacesWinnerFirst)
{
    Leaderboard board = makeBoard(tiedRaces(), std::make_shared<TableScoring>(std::vector<int>{10, 6, 4, 2}),
                                  std::make_shared<MostWinsTieBreaker>());
    std::list<std::string> expected = {"Zed", "Alice", "Bob", "Cat"};
    EXPECT_EQ(board.driverRankings(), expected);

    auto table = board.standings();
    ASSERT_EQ(table.size(), 4u);
    EXPECT_EQ(table[0].name, "Zed");
    EXPECT_EQ(table[0].points, 12);
    EXPECT_EQ(table[0].wins, 1);
    EXPECT_EQ(table[1].wins, 0);
}
