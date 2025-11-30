#pragma once
#include <string>

class Book {
private:
    int id;
    std::string title;
    std::string author;
    std::string genre;
    bool available;
public:
    Book(int id_, const std::string& title_, const std::string& author_, const std::string& genre_)
        : id(id_), title(title_), author(author_), genre(genre_), available(true) {}
    int getId() const { return id; }
    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    std::string getGenre() const { return genre; }
    bool isAvailable() const { return available; }
    void setAvailable(bool v) { available = v; }
};