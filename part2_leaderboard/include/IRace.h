#pragma once

#include <string>
#include <vector>

// Мінімальна абстракція заїзду для Leaderboard: назва та імена учасників у порядку фінішу.
// Завдяки їй Leaderboard тестується без Race та Driver (DIP).
class IRace
{
public:
    virtual ~IRace() = default;
    virtual std::string const& name() const = 0;
    virtual std::vector<std::string> finishingOrder() const = 0;
};
