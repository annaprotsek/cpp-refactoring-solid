#include <iostream>

#include "Implementations.h"
#include "Library.h"

int main()
{
    std::cout << "=== Library with database + e-mail (same output as the original) ===\n";
    {
        DatabaseBookRepository repository;
        EmailNotifier notifier;
        Library library(repository, notifier);

        library.addBook(Book{"The Catcher in the Rye", "J.D. Salinger"});
        library.addBook(Book{"To Kill a Mockingbird", "Harper Lee"});

        ConsoleBookPrinter printer;
        library.displayBooks(printer);
    }

    std::cout << "\n=== Replaced components: in-memory storage + SMS (Library unchanged) ===\n";
    {
        InMemoryBookRepository repository;
        SmsNotifier notifier;
        Library library(repository, notifier);

        library.addBook(Book{"1984", "George Orwell"});
        std::cout << "Saved in memory: " << repository.saved().size() << " book(s)\n";
    }
    return 0;
}
