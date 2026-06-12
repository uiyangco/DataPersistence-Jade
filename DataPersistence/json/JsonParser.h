#pragma once
#include "JsonValue.h"
#include <string_view>

class JsonParser {
public:
    static JsonValue parse(std::string_view input);

private:
    explicit JsonParser(std::string_view input) : input_(input), pos_(0) {}

    JsonValue parseValue();
    JsonValue parseObject();
    JsonValue parseArray();
    JsonValue parseString();
    JsonValue parseNumber();
    JsonValue parseLiteral();

    void skipWhitespace();
    char peek() const;
    char advance();
    bool match(char c);
    void expect(char c);

    std::string_view input_;
    size_t pos_;
};
