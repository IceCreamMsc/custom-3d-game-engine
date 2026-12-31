#include "Source/Launcher/LauncherModel.h"

#include "Engine/Serialization/SceneSerializer.h"

#include <chrono>
#include <fstream>
#include <iostream>

namespace {

namespace fs = std::filesystem;

bool passed = true;

void Check(bool condition, const char* message) {
    if (condition) return;
    std::cerr << message << '\n';
    passed = false;
}

struct TempDirectory {
    fs::path path = fs::temp_directory_path() /
        ("engine-launcher-" +
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));

    TempDirectory() { fs::create_directories(path); }

    ~TempDirectory() {
        std::error_code error;
        fs::remove_all(path, error);
    }
};

void Touch(const fs::path& path) {
    fs::create_directories(path.parent_path());
    std::ofstream(path) << "x";
}

}

int main() {
    using namespace Engine::Launch;
    const TempDirectory temp;
    const fs::path root = temp.path / "project";
    Touch(root / "Assets" / "Fonts" / "JetBrainsMono-Regular.ttf");
    fs::create_directories(root / "Builds");

    Check(FindProjectRoot(root / "Builds") == root, "root not found from Builds folder");
    Check(FindProjectRoot(root) == root, "root not found from itself");
    Check(FindProjectRoot(temp.path).empty(), "a root was invented outside the project");

    Check(ListScenes(root).empty(), "missing scene folder should list nothing");

    Check(IsValidSceneName("Level 1"), "plain name rejected");
    Check(IsValidSceneName("boss_room-2"), "name with _ and - rejected");
    Check(!IsValidSceneName(""), "empty name accepted");
    Check(!IsValidSceneName(" Level"), "leading space accepted");
    Check(!IsValidSceneName("Level "), "trailing space accepted");
    Check(!IsValidSceneName("../escape"), "path traversal accepted");
    Check(!IsValidSceneName("a/b"), "separator accepted");
    Check(!IsValidSceneName("nul"), "reserved Windows name accepted");
    Check(!IsValidSceneName(std::string(49, 'a')), "overlong name accepted");

    fs::path created;
    std::string error;
    Check(CreateScene(root, "Level 1", created, error), "scene was not created");
    Check(created == fs::path("Assets") / "Scenes" / "Level 1.scene.json", "wrong scene path");
    Engine::Scene loaded;
    Check(Engine::SceneSerializer::Load(root / created, loaded, error), "new scene does not load");
    Check(loaded.GetName() == "Level 1", "new scene has the wrong name");
    Check(loaded.GetObjects().size() == 1 &&
        loaded.GetObjects().front().type == Engine::ObjectType::Cube, "new scene has no starter cube");

    error.clear();
    Check(!CreateScene(root, "Level 1", created, error) && !error.empty(),
        "existing scene was overwritten");
    error.clear();
    Check(!CreateScene(root, "../escape", created, error) && !error.empty(),
        "invalid name was not reported");

    Touch(root / "Assets" / "Scenes" / "Old.scene.json");
    Touch(root / "Assets" / "Scenes" / "notes.txt");
    if (fs::exists(root / "Assets" / "Scenes" / "Level 1.scene.json")) {
        fs::last_write_time(root / "Assets" / "Scenes" / "Old.scene.json",
            fs::last_write_time(root / "Assets" / "Scenes" / "Level 1.scene.json") -
                std::chrono::hours(1));
    }
    const std::vector<SceneEntry> scenes = ListScenes(root);
    Check(scenes.size() == 2, "expected exactly the two scene files");
    Check(scenes.size() == 2 && scenes[0].name == "Level 1" && scenes[1].name == "Old",
        "scenes are not newest first");

    return passed ? 0 : 1;
}
