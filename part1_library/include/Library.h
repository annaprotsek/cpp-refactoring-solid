#pragma once

#include <vector>

#include "Book.h"
#include "IBookPrinter.h"
#include "IBookRepository.h"
#include "INotifier.h"

// Основна логіка: облік книг. Залежності передаються через конструктор (ін'єкція).
class Library
{
public:
    Library(IBookRepository& repository, INotifier& notifier);

    void addBook(const Book& book);
    void displayBooks(IBookPrinter& printer) const;
    const std::vector<Book>& books() const { return books_; }

private:
    std::vector<Book> books_;
    IBookRepository& repository_;
    INotifier& notifier_;
};
