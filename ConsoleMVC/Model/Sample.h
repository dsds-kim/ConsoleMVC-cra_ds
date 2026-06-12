#pragma once
#include <string>

namespace Model {

enum class SampleType { Wafer, Substrate, ThinFilm, Other };
enum class SampleStatus { Registered, InTest, Passed, Failed };

inline std::string to_string(SampleType t) {
    switch (t) {
        case SampleType::Wafer:     return "Wafer(웨이퍼)";
        case SampleType::Substrate: return "Substrate(기판)";
        case SampleType::ThinFilm:  return "ThinFilm(박막)";
        case SampleType::Other:     return "Other(기타)";
    }
    return "Unknown";
}

inline std::string to_string(SampleStatus s) {
    switch (s) {
        case SampleStatus::Registered: return "Registered(등록)";
        case SampleStatus::InTest:     return "InTest(검사중)";
        case SampleStatus::Passed:     return "Passed(합격)";
        case SampleStatus::Failed:     return "Failed(불합격)";
    }
    return "Unknown";
}

struct Sample {
    int         id{};
    std::string name;
    SampleType  type{ SampleType::Wafer };
    SampleStatus status{ SampleStatus::Registered };
    std::string registeredAt;
};

} // namespace Model
