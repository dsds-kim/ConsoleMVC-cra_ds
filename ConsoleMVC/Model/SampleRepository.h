#pragma once
#include "Sample.h"
#include <vector>
#include <optional>

namespace Model {

class SampleRepository {
public:
    int  add(Sample sample);
    bool update(const Sample& sample);
    bool remove(int id);

    std::optional<Sample>  findById(int id) const;
    std::vector<Sample>    findAll() const;

private:
    std::vector<Sample> samples_;
    int nextId_{ 1 };
};

} // namespace Model
