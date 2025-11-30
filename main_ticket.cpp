#include <iostream>
#include "Reader.h"
#include "Librarian.h"
#include "Admin.h"
#include "Branch.h"
#include "Book.h"
#include "LibrarySystem.h"
#include <memory>

int main() {
    LibrarySystem sys;

    auto br1 = std::make_shared<Branch>(1, "Central");
    auto br2 = std::make_shared<Branch>(2, "West Side");

    auto b1 = std::make_shared<Book>(101, "War and Peace", "Tolstoy", "Classic");
    auto b2 = std::make_shared<Book>(102, "Data Structures", "Knuth", "Tech");
    auto b3 = std::make_shared<Book>(103, "C++ Primer", "Lippman", "Tech");

    br1->addBook(b1);
    br1->addBook(b2);
    br2->addBook(b3);

    sys.addBranch(br1);
    sys.addBranch(br2);

    Reader r1(1, "Ivan", "ivan@mail");
    r1.registerInSystem();


    auto results = sys.searchBooks("C++");
    std::cout << "Search results for 'C++':\n";
    for (auto &bk : results) std::cout << "  " << bk->getTitle() << " by " << bk->getAuthor() << "\n";

    sys.reserveBook(r1.getId(), 103, 2, "2025-11-30");
    sys.listActiveReservations();

    sys.cancelReservation(1);
    sys.listActiveReservations();

    sys.analytics();

    return 0;
}