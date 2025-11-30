#pragma once
#include <string>

class User {
protected:
    int id;
    std::string name;
    std::string email;
public:
    User(int id_=0, const std::string& name_ = "", const std::string& email_ = "")
        : id(id_), name(name_), email(email_) {}
    virtual ~User() = default;
    int getId() const { return id; }
    std::string getName() const { return name; }
    std::string getEmail() const { return email; }
};