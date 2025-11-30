#pragma once
#include "User.h"
#include <iostream>

class Librarian : public User {
public:
    Librarian(int id_=0, const std::string& name_ = "", const std::string& email_ = "")
        : User(id_, name_, email_) {}
    void manageCatalog() {
        std::cout << "Librarian " << name << " manages catalog.\n";
    }
};