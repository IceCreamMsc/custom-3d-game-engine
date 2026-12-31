#include "Source/Launcher/LauncherApp.h"
#include "Source/Launcher/LauncherModel.h"
#include "Source/Launcher/LauncherPlatform.h"

#include <system_error>

int main() {
    using namespace Engine::Launch;
    const std::filesystem::path executableDirectory = ExecutableDirectory();
    const std::filesystem::path root = FindProjectRoot(executableDirectory);
    if (root.empty()) {
        ShowFatalError("The project's Assets folder was not found above the launcher.");
        return 1;
    }
    std::error_code error;
    std::filesystem::current_path(root, error);
    if (error) {
        ShowFatalError("Could not open the project folder: " + error.message());
        return 1;
    }
    RunLauncher(root, executableDirectory / "GameEngine.exe");
    return 0;
}
