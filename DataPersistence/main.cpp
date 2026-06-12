#include <iostream>
#include <string>
#include <limits>
#include <format>
#define NOMINMAX
#include <windows.h>
#include "models/User.h"
#include "repository/JsonRepository.h"

static constexpr const char* DATA_FILE = "users.json";

// ---- 입력 헬퍼 -------------------------------------------------------

static std::string inputString(const std::string& prompt) {
    std::cout << prompt;
    std::string val;
    std::getline(std::cin, val);
    return val;
}

static int inputInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int val;
        if (std::cin >> val) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  [!] 숫자를 입력하세요.\n";
    }
}

// ---- CRUD 커맨드 -------------------------------------------------------

static void cmdCreate(JsonRepository<User>& repo) {
    std::cout << "\n--- [C] Create User ---\n";
    auto name  = inputString("  Name  : ");
    auto email = inputString("  Email : ");
    auto age   = inputInt   ("  Age   : ");

    User u(name, email, age);
    if (repo.create(u))
        std::cout << std::format("  [OK] 생성 완료 (ID: {})\n", u.getId());
    else
        std::cout << "  [!] 저장 실패\n";
}

static void cmdRead(JsonRepository<User>& repo) {
    int id = inputInt("\n  조회할 ID: ");
    auto result = repo.read(id);
    if (result)
        result->print();
    else
        std::cout << std::format("  [!] ID {} 를 찾을 수 없습니다.\n", id);
}

static void cmdReadAll(JsonRepository<User>& repo) {
    auto users = repo.readAll();
    std::cout << std::format("\n--- [R] All Users ({}) ---\n", users.size());
    if (users.empty()) {
        std::cout << "  (데이터 없음)\n";
        return;
    }
    std::cout << std::string(72, '-') << '\n';
    for (const auto& u : users)
        u.print();
    std::cout << std::string(72, '-') << '\n';
}

static void cmdUpdate(JsonRepository<User>& repo) {
    int id = inputInt("\n  수정할 ID: ");
    auto result = repo.read(id);
    if (!result) {
        std::cout << std::format("  [!] ID {} 를 찾을 수 없습니다.\n", id);
        return;
    }
    std::cout << "  현재: ";
    result->print();
    std::cout << "  (변경 없으면 Enter 입력)\n";

    auto name   = inputString("  New Name  [" + result->getName()               + "]: ");
    auto email  = inputString("  New Email [" + result->getEmail()              + "]: ");
    auto ageStr = inputString("  New Age   [" + std::to_string(result->getAge()) + "]: ");

    if (!name.empty())   result->setName(name);
    if (!email.empty())  result->setEmail(email);
    if (!ageStr.empty()) {
        try { result->setAge(std::stoi(ageStr)); }
        catch (...) { std::cout << "  [!] 나이 파싱 실패 — 기존 값 유지\n"; }
    }

    if (repo.update(*result))
        std::cout << "  [OK] 업데이트 완료\n";
    else
        std::cout << "  [!] 업데이트 실패\n";
}

static void cmdDelete(JsonRepository<User>& repo) {
    int id = inputInt("\n  삭제할 ID: ");
    if (repo.remove(id))
        std::cout << std::format("  [OK] ID {} 삭제 완료\n", id);
    else
        std::cout << std::format("  [!] ID {} 를 찾을 수 없습니다.\n", id);
}

// ---- 진입점 -----------------------------------------------------------

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    JsonRepository<User> repo(DATA_FILE);

    std::cout << "==========================================\n";
    std::cout << "    JSON Data Persistence — CRUD PoC     \n";
    std::cout << "==========================================\n";
    std::cout << "  데이터 파일: " << DATA_FILE << "\n";

    while (true) {
        std::cout << "\n  [1] Create   [2] Read (by ID)   [3] Read All\n"
                     "  [4] Update   [5] Delete          [0] Exit\n"
                     "  > ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: cmdCreate(repo);  break;
            case 2: cmdRead(repo);    break;
            case 3: cmdReadAll(repo); break;
            case 4: cmdUpdate(repo);  break;
            case 5: cmdDelete(repo);  break;
            case 0:
                std::cout << "\n  종료합니다.\n";
                return 0;
            default:
                std::cout << "  [!] 유효하지 않은 선택입니다.\n";
        }
    }
}
