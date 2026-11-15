#pragma once

#include <string>

// Лише дані про книгу (SRP): без збереження, сповіщень і виведення. Поля інкапсульовано.
class Book
{
public:
    Book(std::string title, std::string author);

    const std::string& title() const { return title_; }
    const std::string& author() const { return author_; }

private:
    std::string title_;
    std::string author_;
};
