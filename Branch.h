#pragma once
#include "Book.h"
#include <vector>
#include <memory>
#include <string>
#include <algorithm>

class Branch {
private:
    int id;
    std::string name;
    std::vector<std::shared_ptr<Book>> books;
public:
    Branch(int id_, const std::string& name_) : id(id_), name(name_) {}
    int getId() const { return id; }
    std::string getName() const { return name; }

    void addBook(const std::shared_ptr<Book>& b) { books.push_back(b); }
    void removeBook(int bookId) {
        books.erase(std::remove_if(books.begin(), books.end(),
            [&](const std::shared_ptr<Book>& b){ return b->getId() == bookId; }), books.end());
    }
    std::vector<std::shared_ptr<Book>> searchByTitle(const std::string& q) const {
        std::vector<std::shared_ptr<Book>> res;
        for (auto &b : books)
            if (b->getTitle().find(q) != std::string::npos) res.push_back(b);
        return res;
    }
    const std::vector<std::shared_ptr<Book>>& getBooks() const { return books; }
};