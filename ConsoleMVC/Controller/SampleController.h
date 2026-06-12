#pragma once
#include "IController.h"
#include "../Model/Sample.h"
#include "../Model/SampleRepository.h"
#include "../View/SampleView.h"
#include <string>

namespace Controller {

class SampleController : public IController {
public:
    SampleController(Model::SampleRepository& repo, View::SampleView& view);
    void run() override;

private:
    Model::SampleRepository& repo_;
    View::SampleView&        view_;

    void handleList();
    void handleAdd();
    void handleFind();
    void handleUpdate();
    void handleDelete();

    int         readInt(const std::string& prompt);
    std::string readLine(const std::string& prompt);
    Model::SampleType   readSampleType();
    Model::SampleStatus readSampleStatus();
};

} // namespace Controller
