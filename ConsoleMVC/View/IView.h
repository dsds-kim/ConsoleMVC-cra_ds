#pragma once
#include <string>

namespace View {

class IView {
public:
    virtual ~IView() = default;

    virtual void showMainMenu() = 0;
    virtual void showMessage(const std::string& msg) = 0;
    virtual void showError(const std::string& error) = 0;
};

} // namespace View
