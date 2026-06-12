#include "JsonParser.h"
#include <stdexcept>
#include <cctype>

JsonValue JsonParser::parse(std::string_view input) {
    JsonParser p(input);
    p.skipWhitespace();
    return p.parseValue();
}

void JsonParser::skipWhitespace() {
    while (pos_ < input_.size()) {
        char c = input_[pos_];
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') ++pos_;
        else break;
    }
}

char JsonParser::peek() const {
    return (pos_ < input_.size()) ? input_[pos_] : '\0';
}

char JsonParser::advance() {
    if (pos_ >= input_.size())
        throw std::runtime_error("Unexpected end of JSON input");
    return input_[pos_++];
}

bool JsonParser::match(char c) {
    if (peek() == c) { ++pos_; return true; }
    return false;
}

void JsonParser::expect(char c) {
    char got = advance();
    if (got != c)
        throw std::runtime_error(std::string("Expected '") + c + "' but got '" + got + "'");
}

JsonValue JsonParser::parseValue() {
    skipWhitespace();
    char c = peek();
    if (c == '{')                    return parseObject();
    if (c == '[')                    return parseArray();
    if (c == '"')                    return parseString();
    if (c == 't' || c == 'f' || c == 'n') return parseLiteral();
    if (c == '-' || std::isdigit(c)) return parseNumber();
    throw std::runtime_error(std::string("Unexpected character: '") + c + "'");
}

JsonValue JsonParser::parseObject() {
    expect('{');
    JsonValue::Object obj;
    skipWhitespace();
    if (match('}')) return JsonValue(std::move(obj));

    while (true) {
        skipWhitespace();
        if (peek() != '"')
            throw std::runtime_error("Expected string key in object");
        std::string key = parseString().getString();
        skipWhitespace();
        expect(':');
        skipWhitespace();
        obj[key] = parseValue();
        skipWhitespace();
        if (match('}')) break;
        expect(',');
    }
    return JsonValue(std::move(obj));
}

JsonValue JsonParser::parseArray() {
    expect('[');
    JsonValue::Array arr;
    skipWhitespace();
    if (match(']')) return JsonValue(std::move(arr));

    while (true) {
        skipWhitespace();
        arr.push_back(parseValue());
        skipWhitespace();
        if (match(']')) break;
        expect(',');
    }
    return JsonValue(std::move(arr));
}

JsonValue JsonParser::parseString() {
    expect('"');
    std::string result;
    while (true) {
        char c = advance();
        if (c == '"') break;
        if (c == '\\') {
            char esc = advance();
            switch (esc) {
                case '"':  result += '"';  break;
                case '\\': result += '\\'; break;
                case '/':  result += '/';  break;
                case 'n':  result += '\n'; break;
                case 'r':  result += '\r'; break;
                case 't':  result += '\t'; break;
                default:   result += esc;  break;
            }
        } else {
            result += c;
        }
    }
    return JsonValue(std::move(result));
}

JsonValue JsonParser::parseNumber() {
    size_t start = pos_;
    if (peek() == '-') ++pos_;
    while (pos_ < input_.size() && std::isdigit(input_[pos_])) ++pos_;
    if (pos_ < input_.size() && input_[pos_] == '.') {
        ++pos_;
        while (pos_ < input_.size() && std::isdigit(input_[pos_])) ++pos_;
    }
    if (pos_ < input_.size() && (input_[pos_] == 'e' || input_[pos_] == 'E')) {
        ++pos_;
        if (pos_ < input_.size() && (input_[pos_] == '+' || input_[pos_] == '-')) ++pos_;
        while (pos_ < input_.size() && std::isdigit(input_[pos_])) ++pos_;
    }
    std::string numStr(input_.substr(start, pos_ - start));
    return JsonValue(std::stod(numStr));
}

JsonValue JsonParser::parseLiteral() {
    if (input_.substr(pos_, 4) == "true")  { pos_ += 4; return JsonValue(true); }
    if (input_.substr(pos_, 5) == "false") { pos_ += 5; return JsonValue(false); }
    if (input_.substr(pos_, 4) == "null")  { pos_ += 4; return JsonValue(); }
    throw std::runtime_error("Unknown literal value");
}
