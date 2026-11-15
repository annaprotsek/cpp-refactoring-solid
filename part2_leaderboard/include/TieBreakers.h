#pragma once

#include "ITieBreaker.h"

// Поведінка початкового коду: за однакових балів — за алфавітом.
class AlphabeticalTieBreaker : public ITieBreaker
{
public:
    bool precedes(DriverStanding const& a, DriverStanding const& b) const override
    {
        return a.name < b.name;
    }
};

// Індивідуальне розширення: за однакових балів вище той, хто частіше вигравав; далі — за алфавітом.
class MostWinsTieBreaker : public ITieBreaker
{
public:
    bool precedes(DriverStanding const& a, DriverStanding const& b) const override
    {
        if (a.wins != b.wins)
            return a.wins > b.wins;
        return a.name < b.name;
    }
};
