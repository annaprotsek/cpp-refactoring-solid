#pragma once

#include "Book.h"

// Абстракція сховища книг (DIP): Library залежить від інтерфейсу, а не від бази даних.
class IBookRepository
{
public:
    virtual ~IBookRepository() = default;
    virtual void save(const Book& book) = 0;
};
