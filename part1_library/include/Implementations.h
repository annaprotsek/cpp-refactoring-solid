#pragma once

#include <iostream>
#include <vector>

#include "IBookPrinter.h"
#include "IBookRepository.h"
#include "INotifier.h"

// Реалізація «база даних» (імітація, як у початковому коді).
class DatabaseBookRepository : public IBookRepository
{
public:
    explicit DatabaseBookRepository(std::ostream& out = std::cout) : out_(out) {}
    void save(const Book& book) override;
private:
    std::ostream& out_;
};

// Альтернативне сховище: заміна без змін у Library.
class InMemoryBookRepository : public IBookRepository
{
public:
    void save(const Book& book) override { saved_.push_back(book); }
    const std::vector<Book>& saved() const { return saved_; }
private:
    std::vector<Book> saved_;
};

class EmailNotifier : public INotifier
{
public:
    explicit EmailNotifier(std::ostream& out = std::cout) : out_(out) {}
    void notifyBookAdded(const Book& book) override;
private:
    std::ostream& out_;
};

// Альтернативний канал сповіщень.
class SmsNotifier : public INotifier
{
public:
    explicit SmsNotifier(std::ostream& out = std::cout) : out_(out) {}
    void notifyBookAdded(const Book& book) override;
private:
    std::ostream& out_;
};

class ConsoleBookPrinter : public IBookPrinter
{
public:
    explicit ConsoleBookPrinter(std::ostream& out = std::cout) : out_(out) {}
    void print(const Book& book) override;
private:
    std::ostream& out_;
};
