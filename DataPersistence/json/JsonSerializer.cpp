#include "JsonSerializer.h"
#include <sstream>

std::string JsonSerializer::indentStr(int level) {
    return std::string(static_cast<size_t>(level) * 2, ' ');
}

std::string JsonSerializer::serializeString(const std::string& s) {
    std::string r = "\"";
    for (char c : s) {
        switch (c) {
            case '"':  r += "\\\""; break;
            case '\\': r += "\\\\"; break;
            case '\n': r += "\\n";  break;
            case '\r': r += "\\r";  break;
            case '\t': r += "\\t";  break;
            default:   r += c;      break;
        }
    }
    r += '"';
    return r;
}

std::string JsonSerializer::serialize(const JsonValue& val, bool pretty, int indent) {
    if (val.isNull())   return "null";
    if (val.isBool())   return val.getBool() ? "true" : "false";

    if (val.isNumber()) {
        std::ostringstream oss;
        double d = val.getNumber();
        if (d == static_cast<double>(static_cast<long long>(d)))
            oss << static_cast<long long>(d);
        else
            oss << d;
        return oss.str();
    }

    if (val.isString()) return serializeString(val.getString());

    if (val.isArray()) {
        const auto& arr = val.getArray();
        if (arr.empty()) return "[]";
        std::string r = "[";
        for (size_t i = 0; i < arr.size(); ++i) {
            if (pretty) r += "\n" + indentStr(indent + 1);
            r += serialize(arr[i], pretty, indent + 1);
            if (i + 1 < arr.size()) r += ",";
        }
        if (pretty) r += "\n" + indentStr(indent);
        r += "]";
        return r;
    }

    if (val.isObject()) {
        const auto& obj = val.getObject();
        if (obj.empty()) return "{}";
        std::string r = "{";
        bool first = true;
        for (const auto& [key, value] : obj) {
            if (!first) r += ",";
            if (pretty) r += "\n" + indentStr(indent + 1);
            r += serializeString(key) + ": " + serialize(value, pretty, indent + 1);
            first = false;
        }
        if (pretty) r += "\n" + indentStr(indent);
        r += "}";
        return r;
    }

    return "null";
}
