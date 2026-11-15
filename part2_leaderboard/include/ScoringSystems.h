#pragma once

#include <vector>

#include "IScoringSystem.h"

// Таблична система: місця за межами таблиці отримують 0 балів.
class TableScoring : public IScoringSystem
{
public:
    explicit TableScoring(std::vector<int> points) : m_points(std::move(points)) {}
    int pointsFor(std::size_t position) const override
    {
        return position < m_points.size() ? m_points[position] : 0;
    }

private:
    std::vector<int> m_points;
};

// Початкова система з Kata: 25 / 18 / 15.
class ClassicScoring : public TableScoring
{
public:
    ClassicScoring() : TableScoring({25, 18, 15}) {}
};

// Індивідуальне розширення: система «Формула-1» (топ-10).
class FormulaOneScoring : public TableScoring
{
public:
    FormulaOneScoring() : TableScoring({25, 18, 15, 12, 10, 8, 6, 4, 2, 1}) {}
};
