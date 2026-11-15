#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <sstream>

#include "Implementations.h"
#include "Library.h"

using ::testing::InSequence;
using ::testing::Ref;

namespace
{
class MockRepository : public IBookRepository
{
public:
    MOCK_METHOD(void, save, (const Book&), (override));
};

class MockNotifier : public INotifier
{
public:
    MOCK_METHOD(void, notifyBookAdded, (const Book&), (override));
};

TEST(Book, ExposesDataThroughGetters)
{
    Book book{"Dune", "Frank Herbert"};
    EXPECT_EQ(book.title(), "Dune");
    EXPECT_EQ(book.author(), "Frank Herbert");
}

TEST(Library, AddBookStoresSavesAndNotifies)
{
    MockRepository repository;
    MockNotifier notifier;
    Library library(repository, notifier);

    Book book{"Dune", "Frank Herbert"};
    InSequence order;                                  // як в оригіналі: збереження, потім сповіщення
    EXPECT_CALL(repository, save(::testing::_)).Times(1);
    EXPECT_CALL(notifier, notifyBookAdded(::testing::_)).Times(1);

    library.addBook(book);

    ASSERT_EQ(library.books().size(), 1u);
    EXPECT_EQ(library.books()[0].title(), "Dune");
}

TEST(Library, WorksWithAnyReplacementComponents)
{
    InMemoryBookRepository repository;
    std::ostringstream sms;
    SmsNotifier notifier(sms);
    Library library(repository, notifier);

    library.addBook(Book{"1984", "George Orwell"});

    ASSERT_EQ(repository.saved().size(), 1u);
    EXPECT_EQ(repository.saved()[0].author(), "George Orwell");
    EXPECT_EQ(sms.str(), "Sending SMS: new book \"1984\"\n");
}

// Поведінка збережена: вивід збігається з виводом початкової програми.
TEST(Library, OutputMatchesOriginalProgram)
{
    std::ostringstream out;
    DatabaseBookRepository repository(out);
    EmailNotifier notifier(out);
    ConsoleBookPrinter printer(out);
    Library library(repository, notifier);

    library.addBook(Book{"The Catcher in the Rye", "J.D. Salinger"});
    library.addBook(Book{"To Kill a Mockingbird", "Harper Lee"});
    library.displayBooks(printer);

    const std::string expected =
        "Saving book to database...\n"
        "Sending email notification about the new book...\n"
        "Saving book to database...\n"
        "Sending email notification about the new book...\n"
        "Title: The Catcher in the Rye, Author: J.D. Salinger\n"
        "Title: To Kill a Mockingbird, Author: Harper Lee\n";
    EXPECT_EQ(out.str(), expected);
}
}
