#pragma once
#include "../json/JsonValue.h"
#include <string>

class User {
public:
    User() = default;
    User(std::string name, std::string email, int age)
        : name_(std::move(name)), email_(std::move(email)), age_(age) {}

    int                getId()    const { return id_; }
    const std::string& getName()  const { return name_; }
    const std::string& getEmail() const { return email_; }
    int                getAge()   const { return age_; }

    void setId(int v)           { id_ = v; }
    void setName(std::string v) { name_  = std::move(v); }
    void setEmail(std::string v){ email_ = std::move(v); }
    void setAge(int v)          { age_ = v; }

    static User fromJson(const JsonValue& j);
    JsonValue   toJson()  const;
    void        print()   const;

private:
    int         id_    = 0;
    std::string name_;
    std::string email_;
    int         age_   = 0;
};
