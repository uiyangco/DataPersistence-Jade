#include "User.h"
#include <iostream>
#include <format>

User User::fromJson(const JsonValue& j) {
    User u;
    u.id_    = j["id"].getInt();
    u.name_  = j["name"].getString();
    u.email_ = j["email"].getString();
    u.age_   = j["age"].getInt();
    return u;
}

JsonValue User::toJson() const {
    JsonValue obj = JsonValue::makeObject();
    obj["id"]    = JsonValue(id_);
    obj["name"]  = JsonValue(name_);
    obj["email"] = JsonValue(email_);
    obj["age"]   = JsonValue(age_);
    return obj;
}

void User::print() const {
    std::cout << std::format(
        "  [{:>3}]  Name: {:<20}  Email: {:<30}  Age: {}\n",
        id_, name_, email_, age_);
}
