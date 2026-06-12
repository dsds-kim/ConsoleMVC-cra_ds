#pragma once

namespace Controller {

class IController {
public:
    virtual ~IController() = default;
    virtual void run() = 0;
};

} // namespace Controller
