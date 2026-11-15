#pragma once

#include <cstddef>

// Система нарахування балів (Strategy). position — 0-based місце на фініші.
class IScoringSystem
{
public:
    virtual ~IScoringSystem() = default;
    virtual int pointsFor(std::size_t position) const = 0;
};
