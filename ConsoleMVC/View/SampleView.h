#pragma once
#include "IView.h"
#include "../Model/Sample.h"
#include <vector>

namespace View {

class SampleView : public IView {
public:
    void showMainMenu() override;
    void showMessage(const std::string& msg) override;
    void showError(const std::string& error) override;

    void showSample(const Model::Sample& sample) const;
    void showSampleList(const std::vector<Model::Sample>& samples) const;
};

} // namespace View
