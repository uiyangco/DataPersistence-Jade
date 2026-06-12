#pragma once
#include <string>
#include <vector>
#include <map>
#include <variant>
#include <stdexcept>

class JsonValue {
public:
    using Null   = std::monostate;
    using Object = std::map<std::string, JsonValue>;
    using Array  = std::vector<JsonValue>;
    using Variant = std::variant<Null, bool, double, std::string, Array, Object>;

    JsonValue() = default;
    JsonValue(std::nullptr_t) {}
    explicit JsonValue(bool v) : v_(v) {}
    JsonValue(int v)           : v_(static_cast<double>(v)) {}
    JsonValue(double v)        : v_(v) {}
    JsonValue(const char* s)   : v_(std::string(s)) {}
    JsonValue(std::string s)   : v_(std::move(s)) {}
    JsonValue(Array a)         : v_(std::move(a)) {}
    JsonValue(Object o)        : v_(std::move(o)) {}

    static JsonValue makeObject() { return JsonValue(Object{}); }
    static JsonValue makeArray()  { return JsonValue(Array{}); }

    bool isNull()   const { return std::holds_alternative<Null>(v_); }
    bool isBool()   const { return std::holds_alternative<bool>(v_); }
    bool isNumber() const { return std::holds_alternative<double>(v_); }
    bool isString() const { return std::holds_alternative<std::string>(v_); }
    bool isArray()  const { return std::holds_alternative<Array>(v_); }
    bool isObject() const { return std::holds_alternative<Object>(v_); }

    bool               getBool()   const { return std::get<bool>(v_); }
    double             getNumber() const { return std::get<double>(v_); }
    int                getInt()    const { return static_cast<int>(std::get<double>(v_)); }
    const std::string& getString() const { return std::get<std::string>(v_); }
    const Array&       getArray()  const { return std::get<Array>(v_); }
    Array&             getArray()        { return std::get<Array>(v_); }
    const Object&      getObject() const { return std::get<Object>(v_); }
    Object&            getObject()       { return std::get<Object>(v_); }

    JsonValue& operator[](const std::string& key) {
        if (isNull()) v_ = Object{};
        return std::get<Object>(v_)[key];
    }
    const JsonValue& operator[](const std::string& key) const {
        return std::get<Object>(v_).at(key);
    }
    JsonValue& operator[](size_t idx) {
        return std::get<Array>(v_)[idx];
    }
    const JsonValue& operator[](size_t idx) const {
        return std::get<Array>(v_)[idx];
    }

    bool contains(const std::string& key) const {
        if (!isObject()) return false;
        return std::get<Object>(v_).count(key) > 0;
    }

    size_t size() const {
        if (isArray())  return std::get<Array>(v_).size();
        if (isObject()) return std::get<Object>(v_).size();
        return 0;
    }

    void push_back(JsonValue val) {
        if (isNull()) v_ = Array{};
        std::get<Array>(v_).push_back(std::move(val));
    }

private:
    Variant v_;
};
