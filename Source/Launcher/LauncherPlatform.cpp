#include "Source/Launcher/LauncherPlatform.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <system_error>

namespace Engine::Launch {

std::filesystem::path ExecutableDirectory() {
    std::wstring buffer(MAX_PATH, L'\0');
    for (;;) {
        const DWORD length = GetModuleFileNameW(nullptr, buffer.data(),
            static_cast<DWORD>(buffer.size()));
        if (length == 0) return std::filesystem::current_path();
        if (length < buffer.size()) {
            buffer.resize(length);
            return std::filesystem::path(buffer).parent_path();
        }
        buffer.resize(buffer.size() * 2);
    }
}

bool StartEditor(const std::filesystem::path& editor, const std::filesystem::path& workingDirectory,
    const std::filesystem::path& scene, std::string& error) {
    std::error_code fileError;
    if (!std::filesystem::exists(editor, fileError)) {
        error = "GameEngine.exe was not found next to the launcher. Build the project first.";
        return false;
    }

    std::wstring command = L"\"" + editor.wstring() + L"\"";
    if (!scene.empty()) command += L" \"" + scene.wstring() + L"\"";

    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(editor.wstring().c_str(), command.data(), nullptr, nullptr, FALSE,
            CREATE_NO_WINDOW, nullptr, workingDirectory.wstring().c_str(), &startup, &process)) {
        error = "Could not start the editor (Windows error " +
            std::to_string(GetLastError()) + ").";
        return false;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return true;
}

void ShowFatalError(const std::string& message) {
    MessageBoxA(nullptr, message.c_str(), "Custom 3D Game Engine", MB_OK | MB_ICONERROR);
}

}
