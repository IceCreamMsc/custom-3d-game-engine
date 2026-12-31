#include "Engine/Core/Application.h"

int main(int argc, char** argv) {
    Engine::Application application;
    application.Run(argc > 1 ? argv[1] : "");
    return 0;
}