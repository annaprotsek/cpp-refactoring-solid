#include "../include/Race.h"
#include "../include/ScoringSystems.h"

Race::Race(std::string const& name, std::list<Driver> const& drivers) : m_name(name)
{
    for (Driver const& driver : drivers)
        m_participants.push_back(std::make_shared<Driver>(driver));
}

Race::Race(std::string const& name, ParticipantList participants)
    : m_name(name), m_participants(std::move(participants))
{}

int Race::position(Driver const& driver) const
{
    int index = 0;
    for (auto const& participant : m_participants)
    {
        if (*participant == driver)
            return index;
        ++index;
    }
    return -1;
}

int Race::getPoints(Driver const& driver) const
{
    int pos = position(driver);
    if (pos < 0)
        return 0;
    return ClassicScoring().pointsFor(static_cast<std::size_t>(pos));
}

std::list<Driver> Race::getResults() const
{
    std::list<Driver> results;
    for (auto const& participant : m_participants)
        results.push_back(*participant);
    return results;
}

std::string Race::getDriverName(Driver const& driver) const
{
    for (auto const& participant : m_participants)
    {
        if (*participant == driver)
            return participant->getDisplayName();
    }
    return {};
}

std::string Race::toString() const
{
    return m_name;
}

std::string const& Race::name() const
{
    return m_name;
}

std::vector<std::string> Race::finishingOrder() const
{
    std::vector<std::string> order;
    order.reserve(m_participants.size());
    for (auto const& participant : m_participants)
        order.push_back(participant->getDisplayName());
    return order;
}
