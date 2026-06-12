#include "SampleRepository.h"
#include <algorithm>
#include <ranges>

namespace Model {

int SampleRepository::add(Sample sample) {
    sample.id = nextId_++;
    samples_.push_back(std::move(sample));
    return samples_.back().id;
}

bool SampleRepository::update(const Sample& sample) {
    auto it = std::ranges::find_if(samples_, [&](const Sample& s) { return s.id == sample.id; });
    if (it == samples_.end()) return false;
    *it = sample;
    return true;
}

bool SampleRepository::remove(int id) {
    auto it = std::ranges::find_if(samples_, [id](const Sample& s) { return s.id == id; });
    if (it == samples_.end()) return false;
    samples_.erase(it);
    return true;
}

std::optional<Sample> SampleRepository::findById(int id) const {
    auto it = std::ranges::find_if(samples_, [id](const Sample& s) { return s.id == id; });
    if (it == samples_.end()) return std::nullopt;
    return *it;
}

std::vector<Sample> SampleRepository::findAll() const {
    return samples_;
}

} // namespace Model
