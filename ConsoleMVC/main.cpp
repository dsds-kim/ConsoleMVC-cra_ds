#include <windows.h>
#include "Model/SampleRepository.h"
#include "View/SampleView.h"
#include "Controller/SampleController.h"

int main() {
    // 콘솔 UTF-8 출력 설정 (한글 표시)
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Model::SampleRepository    repo;
    View::SampleView           view;
    Controller::SampleController controller(repo, view);

    controller.run();
    return 0;
}
