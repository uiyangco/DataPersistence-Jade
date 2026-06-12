#pragma once
#include "IRepository.h"
#include "../json/JsonValue.h"
#include "../json/JsonParser.h"
#include "../json/JsonSerializer.h"
#include <fstream>
#include <string>
#include <vector>
#include <optional>
#include <algorithm>
#include <filesystem>

// T must provide:
//   static T       fromJson(const JsonValue&)
//   JsonValue      toJson() const
//   int            getId()  const
//   void           setId(int)
template<typename T>
class JsonRepository : public IRepository<T> {
public:
    explicit JsonRepository(const std::string& filePath)
        : filePath_(filePath) {
        load();
    }

    // C: 새 엔티티 저장 (ID 자동 부여)
    bool create(T& entity) override {
        entity.setId(nextId_++);
        data_.push_back(entity);
        return save();
    }

    // R: ID로 단건 조회
    std::optional<T> read(int id) override {
        auto it = std::ranges::find_if(data_, [id](const T& e) {
            return e.getId() == id;
        });
        if (it == data_.end()) return std::nullopt;
        return *it;
    }

    // R: 전체 조회
    std::vector<T> readAll() override {
        return data_;
    }

    // U: 기존 엔티티 수정 (ID 기준)
    bool update(const T& entity) override {
        auto it = std::ranges::find_if(data_, [&](const T& e) {
            return e.getId() == entity.getId();
        });
        if (it == data_.end()) return false;
        *it = entity;
        return save();
    }

    // D: ID로 삭제
    bool remove(int id) override {
        auto it = std::ranges::find_if(data_, [id](const T& e) {
            return e.getId() == id;
        });
        if (it == data_.end()) return false;
        data_.erase(it);
        return save();
    }

private:
    void load() {
        if (!std::filesystem::exists(filePath_)) {
            nextId_ = 1;
            return;
        }
        std::ifstream file(filePath_);
        std::string content((std::istreambuf_iterator<char>(file)),
                             std::istreambuf_iterator<char>());
        if (content.empty()) { nextId_ = 1; return; }

        try {
            JsonValue root = JsonParser::parse(content);
            nextId_ = root.contains("nextId") ? root["nextId"].getInt() : 1;
            if (root.contains("data") && root["data"].isArray()) {
                for (const auto& item : root["data"].getArray())
                    data_.push_back(T::fromJson(item));
            }
        } catch (...) {
            nextId_ = 1;
        }
    }

    bool save() {
        JsonValue root = JsonValue::makeObject();
        root["nextId"] = JsonValue(nextId_);
        JsonValue arr  = JsonValue::makeArray();
        for (const auto& item : data_)
            arr.push_back(item.toJson());
        root["data"] = std::move(arr);

        std::ofstream file(filePath_);
        if (!file) return false;
        file << JsonSerializer::serialize(root, true, 0);
        return true;
    }

    std::string  filePath_;
    std::vector<T> data_;
    int nextId_ = 1;
};
