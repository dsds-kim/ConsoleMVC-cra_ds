#include "SampleController.h"
#include <iostream>
#include <format>
#include <chrono>
#include <ctime>

namespace Controller {

SampleController::SampleController(Model::SampleRepository& repo, View::SampleView& view)
    : repo_(repo), view_(view) {}

void SampleController::run() {
    while (true) {
        view_.showMainMenu();
        switch (readInt("")) {
            case 1: handleList();   break;
            case 2: handleAdd();    break;
            case 3: handleFind();   break;
            case 4: handleUpdate(); break;
            case 5: handleDelete(); break;
            case 0:
                view_.showMessage("프로그램을 종료합니다.");
                return;
            default:
                view_.showError("잘못된 선택입니다. 다시 입력하세요.");
        }
    }
}

void SampleController::handleList() {
    view_.showSampleList(repo_.findAll());
}

void SampleController::handleAdd() {
    Model::Sample s;
    s.name   = readLine("시료 이름: ");
    s.type   = readSampleType();
    s.status = Model::SampleStatus::Registered;

    // 등록일: 현재 날짜
    std::time_t now = std::time(nullptr);
    std::tm tm_buf{};
    localtime_s(&tm_buf, &now);
    char buf[16]{};
    std::strftime(buf, sizeof(buf), "%Y-%m-%d", &tm_buf);
    s.registeredAt = buf;

    int id = repo_.add(std::move(s));
    view_.showMessage(std::format("시료 #{} 등록 완료.", id));
}

void SampleController::handleFind() {
    int id = readInt("조회할 시료 ID: ");
    auto result = repo_.findById(id);
    if (!result) {
        view_.showError(std::format("ID {} 시료를 찾을 수 없습니다.", id));
        return;
    }
    view_.showSample(*result);
}

void SampleController::handleUpdate() {
    int id = readInt("수정할 시료 ID: ");
    auto result = repo_.findById(id);
    if (!result) {
        view_.showError(std::format("ID {} 시료를 찾을 수 없습니다.", id));
        return;
    }

    Model::Sample updated = *result;
    updated.name   = readLine(std::format("새 이름 (현재: {}): ", updated.name));
    updated.status = readSampleStatus();

    repo_.update(updated);
    view_.showMessage("시료 정보가 수정되었습니다.");
}

void SampleController::handleDelete() {
    int id = readInt("삭제할 시료 ID: ");
    if (repo_.remove(id))
        view_.showMessage(std::format("시료 #{} 삭제 완료.", id));
    else
        view_.showError(std::format("ID {} 시료를 찾을 수 없습니다.", id));
}

int SampleController::readInt(const std::string& prompt) {
    if (!prompt.empty()) std::cout << prompt;
    int value{};
    std::cin >> value;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

std::string SampleController::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

Model::SampleType SampleController::readSampleType() {
    std::cout << "종류 선택 (1:Wafer 2:Substrate 3:ThinFilm 4:Other): ";
    switch (readInt("")) {
        case 1: return Model::SampleType::Wafer;
        case 2: return Model::SampleType::Substrate;
        case 3: return Model::SampleType::ThinFilm;
        default: return Model::SampleType::Other;
    }
}

Model::SampleStatus SampleController::readSampleStatus() {
    std::cout << "상태 선택 (1:Registered 2:InTest 3:Passed 4:Failed): ";
    switch (readInt("")) {
        case 1: return Model::SampleStatus::Registered;
        case 2: return Model::SampleStatus::InTest;
        case 3: return Model::SampleStatus::Passed;
        default: return Model::SampleStatus::Failed;
    }
}

} // namespace Controller
