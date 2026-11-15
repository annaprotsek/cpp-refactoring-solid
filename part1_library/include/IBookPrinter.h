#pragma once

#include "Book.h"

// Абстракція подання книги (відокремлює виведення від моделі).
class IBookPrinter
{
public:
    virtual ~IBookPrinter() = default;
    virtual void print(const Book& book) = 0;
};
