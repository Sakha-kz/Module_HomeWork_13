#pragma once
#include "Branch.h"
#include "Reservation.h"
#include "User.h"
#include <vector>
#include <memory>
#include <algorithm>
#include <iostream>

class LibrarySystem {
private:
    std::vector<std::shared_ptr<Branch>> branches;
    std::vector<std::shared_ptr<Reservation>> reservations;
    int nextReservationId = 1;
public:
    LibrarySystem() = default;

    void addBranch(const std::shared_ptr<Branch>& b) {
        branches.push_back(b);
        std::cout << "Branch added: " << b->getName() << "\n";
    }
    void removeBranch(int branchId) {
        branches.erase(std::remove_if(branches.begin(), branches.end(),
            [&](const std::shared_ptr<Branch>& br){ return br->getId() == branchId; }), branches.end());
        std::cout << "Branch removed: " << branchId << "\n";
    }
    std::vector<std::shared_ptr<Branch>> listBranches() const { return branches; }


    std::vector<std::shared_ptr<Book>> searchBooks(const std::string& q) const {
        std::vector<std::shared_ptr<Book>> res;
        for (auto &br : branches) {
            auto v = br->searchByTitle(q);
            res.insert(res.end(), v.begin(), v.end());
        }
        return res;
    }

    bool reserveBook(int readerId, int bookId, int branchId, const std::string& date) {
        auto br_it = std::find_if(branches.begin(), branches.end(),
            [&](const std::shared_ptr<Branch>& b){ return b->getId() == branchId; });
        if (br_it == branches.end()) return false;
        auto &books = (*br_it)->getBooks();
        auto book_it = std::find_if(books.begin(), books.end(),
            [&](const std::shared_ptr<Book>& b){ return b->getId() == bookId; });
        if (book_it == books.end()) return false;
        if (!(*book_it)->isAvailable()) return false;
        reservations.push_back(std::make_shared<Reservation>(nextReservationId++, readerId, bookId, branchId, date));
        (*book_it)->setAvailable(false);
        std::cout << "Book reserved: bookId="<<bookId<<" by readerId="<<readerId<<"\n";
        return true;
    }

    bool cancelReservation(int reservationId) {
        auto it = std::find_if(reservations.begin(), reservations.end(),
            [&](const std::shared_ptr<Reservation>& r){ return r->getId() == reservationId; });
        if (it == reservations.end()) return false;
        // free book
        int bid = (*it)->getBookId();
        int brId = (*it)->getBranchId();
        auto br_it = std::find_if(branches.begin(), branches.end(),
            [&](const std::shared_ptr<Branch>& b){ return b->getId() == brId; });
        if (br_it != branches.end()) {
            auto &books = (*br_it)->getBooks();
            auto book_it = std::find_if(books.begin(), books.end(),
                [&](const std::shared_ptr<Book>& b){ return b->getId() == bid; });
            if (book_it != books.end()) (*book_it)->setAvailable(true);
        }
        reservations.erase(it);
        std::cout << "Reservation cancelled: id="<<reservationId<<"\n";
        return true;
    }

    std::vector<std::shared_ptr<Reservation>> getReservationsByReader(int readerId) const {
        std::vector<std::shared_ptr<Reservation>> res;
        for (auto &r : reservations)
            if (r->getReaderId() == readerId) res.push_back(r);
        return res;
    }

    void listActiveReservations() const {
        std::cout << "Active reservations:\n";
        for (auto &r : reservations)
            std::cout << "  Reservation " << r->getId() << " bookId=" << r->getBookId() << " readerId=" << r->getReaderId() << " branch=" << r->getBranchId() << " date="<<r->getDate()<<"\n";
    }

    bool issueBook(int reservationId) {
        auto it = std::find_if(reservations.begin(), reservations.end(),
            [&](const std::shared_ptr<Reservation>& r){ return r->getId() == reservationId; });
        if (it == reservations.end()) return false;
        reservations.erase(it);
        std::cout << "Book issued (reservation removed) id="<<reservationId<<"\n";
        return true;
    }

    void analytics() const {
        int totalBranches = branches.size();
        int totalBooks = 0;
        for (auto &b : branches) totalBooks += b->getBooks().size();
        std::cout << "Analytics: branches="<<totalBranches<<", totalBooks="<<totalBooks<<", activeReservations="<<reservations.size()<<"\n";
    }
};