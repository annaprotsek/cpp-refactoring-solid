#pragma once

#include "DriverStanding.h"

// Правило впорядкування учасників з однаковою кількістю балів (Strategy).
class ITieBreaker
{
public:
    virtual ~ITieBreaker() = default;
    virtual bool precedes(DriverStanding const& a, DriverStanding const& b) const = 0;
};
