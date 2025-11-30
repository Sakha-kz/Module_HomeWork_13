#pragma once
#include "User.h"
#include <iostream>

class Admin : public User {
public:
    Admin(int id_=0, const std::string& name_ = "", const std::string& email_ = "")
        : User(id_, name_, email_) {}
    void manageBranches() {
        std::cout << "Admin " << name << " manages branches.\n";
    }
};