#pragma once
#include "User.h"
#include <iostream>

class Reader : public User {
public:
    Reader(int id_=0, const std::string& name_ = "", const std::string& email_ = "")
        : User(id_, name_, email_) {}
    void registerInSystem() {
        std::cout << "Reader registered: " << name << " (" << email << ")\n";
    }
};