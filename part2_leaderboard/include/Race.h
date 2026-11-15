#pragma once

#include "Driver.h"
#include "IRace.h"

#include <list>
#include <memory>
#include <string>
#include <vector>

class Race : public IRace
{
public:
    using ParticipantList = std::vector<std::shared_ptr<const Driver>>;

    // Сумісність із наявним кодом. Увага: об'єкти копіюються як Driver (зрізання),
    // тому SelfDrivingCar слід передавати через конструктор нижче.
    Race(std::string const& name, std::list<Driver> const& drivers);

    // Поліморфні учасники (Driver, SelfDrivingCar, ...).
    Race(std::string const& name, ParticipantList participants);

    int position(Driver const& driver) const;             // 0-based; -1, якщо не брав участі
    int getPoints(Driver const& driver) const;            // за ClassicScoring; 0, якщо не брав участі
    std::list<Driver> getResults() const;
    std::string getDriverName(Driver const& driver) const;
    std::string toString() const;

    // IRace
    std::string const& name() const override;
    std::vector<std::string> finishingOrder() const override;

private:
    std::string m_name;
    ParticipantList m_participants;
};
