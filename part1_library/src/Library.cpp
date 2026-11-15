#include "Library.h"

#include "Implementations.h"

Book::Book(std::string title, std::string author)
    : title_(std::move(title)), author_(std::move(author))
{}

Library::Library(IBookRepository& repository, INotifier& notifier)
    : repository_(repository), notifier_(notifier)
{}

void Library::addBook(const Book& book)
{
    books_.push_back(book);
    repository_.save(book);
    notifier_.notifyBookAdded(book);
}

void Library::displayBooks(IBookPrinter& printer) const
{
    for (const auto& book : books_)
        printer.print(book);
}

void DatabaseBookRepository::save(const Book&)
{
    out_ << "Saving book to database..." << std::endl;
}

void EmailNotifier::notifyBookAdded(const Book&)
{
    out_ << "Sending email notification about the new book..." << std::endl;
}

void SmsNotifier::notifyBookAdded(const Book& book)
{
    out_ << "Sending SMS: new book \"" << book.title() << "\"" << std::endl;
}

void ConsoleBookPrinter::print(const Book& book)
{
    out_ << "Title: " << book.title() << ", Author: " << book.author() << std::endl;
}
