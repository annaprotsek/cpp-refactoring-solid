#pragma once

#include "Book.h"

// Абстракція механізму сповіщень (OCP/DIP): новий канал = новий клас.
class INotifier
{
public:
    virtual ~INotifier() = default;
    virtual void notifyBookAdded(const Book& book) = 0;
};
