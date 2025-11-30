#pragma once
#include <string>

class Reservation {
private:
    int id;
    int readerId;
    int bookId;
    int branchId;
    std::string date; 
public:
    Reservation(int id_, int readerId_, int bookId_, int branchId_, const std::string& date_)
        : id(id_), readerId(readerId_), bookId(bookId_), branchId(branchId_), date(date_) {}
    int getId() const { return id; }
    int getReaderId() const { return readerId; }
    int getBookId() const { return bookId; }
    int getBranchId() const { return branchId; }
    std::string getDate() const { return date; }
};