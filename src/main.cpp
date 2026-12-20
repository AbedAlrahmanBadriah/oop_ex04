#include "Controller.h"

#include <cstdlib>

int main()
{
    Controller controller;
    if (!controller.init())
    {
        return EXIT_FAILURE;
    }

    controller.run();
    return 0;
}
