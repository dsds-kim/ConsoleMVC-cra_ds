#include "SampleView.h"
#include <iostream>
#include <format>
#include <string>

namespace View {

void SampleView::showMainMenu() {
    std::cout << "\n======== 반도체 시료 관리 시스템 ========\n";
    std::cout << "  1. 시료 목록 조회\n";
    std::cout << "  2. 시료 등록\n";
    std::cout << "  3. 시료 상세 조회\n";
    std::cout << "  4. 시료 정보 수정\n";
    std::cout << "  5. 시료 삭제\n";
    std::cout << "  0. 종료\n";
    std::cout << "=========================================\n";
    std::cout << "선택: ";
}

void SampleView::showMessage(const std::string& msg) {
    std::cout << "[OK] " << msg << '\n';
}

void SampleView::showError(const std::string& error) {
    std::cout << "[ERR] " << error << '\n';
}

void SampleView::showSample(const Model::Sample& s) const {
    std::cout << std::format("--- Sample #{} ---\n", s.id);
    std::cout << std::format("  Name   : {}\n", s.name);
    std::cout << std::format("  Type   : {}\n", Model::to_string(s.type));
    std::cout << std::format("  Status : {}\n", Model::to_string(s.status));
    std::cout << std::format("  Date   : {}\n", s.registeredAt);
}

void SampleView::showSampleList(const std::vector<Model::Sample>& samples) const {
    if (samples.empty()) {
        std::cout << "등록된 시료가 없습니다.\n";
        return;
    }
    std::cout << std::format("{:<4} {:<24} {:<18} {:<18} {}\n",
        "ID", "Name", "Type", "Status", "Date");
    std::cout << std::string(76, '-') << '\n';
    for (const auto& s : samples) {
        std::cout << std::format("{:<4} {:<24} {:<18} {:<18} {}\n",
            s.id, s.name,
            Model::to_string(s.type),
            Model::to_string(s.status),
            s.registeredAt);
    }
}

} // namespace View
