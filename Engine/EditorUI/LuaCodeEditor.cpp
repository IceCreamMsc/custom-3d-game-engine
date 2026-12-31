#include "Engine/EditorUI/LuaCodeEditor.h"

#include "imgui.h"

#include <algorithm>

namespace Engine::EditorUI {
namespace {

// LuaApiEntries is shared by completion and API-reference UI.
const std::vector<LuaApiEntry> ApiEntries = {
    {"print", "print(...)", "Writes values to the editor Console and Output Log."},
    {"game.get_position", "game.get_position()", "Returns the current object's position as x, y, z."},
    {"game.set_position", "game.set_position(x, y, z)", "Sets the current object's world position."},
    {"game.translate", "game.translate(x, y, z)", "Adds a world-space offset to the current object's position."},
    {"game.get_rotation", "game.get_rotation()", "Returns the current object's rotation as x, y, z degrees."},
    {"game.set_rotation", "game.set_rotation(x, y, z)", "Sets the current object's rotation in degrees."},
    {"game.get_scale", "game.get_scale()", "Returns the current object's scale as x, y, z."},
    {"game.set_scale", "game.set_scale(x, y, z)", "Sets the current object's scale."},
    {"input.is_down", "input.is_down(key)", "Returns whether a supported key is currently held."},
    {"input.was_pressed", "input.was_pressed(key)", "Returns whether a supported key was pressed this frame."},
    {"input.was_released", "input.was_released(key)", "Returns whether a supported key was released this frame."},
    {"object.find_object", "object.find_object()", "Returns the ID of the current attached object."},
    {"object.find_object(id)", "object.find_object(id)", "Searches the scene for an object by its ID."},
    {"object.get_object_name", "object.get_object_name()", "Returns the name of the current attached object."},
    {"object.set_object_name", "object.set_object_name(name)", "Sets the name of the current attached object."},
    {"object.get_object_type", "object.get_object_type()", "Returns the type of the current attached object."},
    {"object.set_object_type", "object.set_object_type(type)", "Sets the type of the current attached object."},
    {"object.has_mesh_renderer", "object.has_mesh_renderer()", "Returns whether the current attached object has a Mesh Renderer component."},
    {"object.has_camera", "object.has_camera()", "Returns whether the current attached object has a Camera component."},
    {"object.has_light", "object.has_light()", "Returns whether the current attached object has a Light component."},
    {"object.has_rigid_body", "object.has_rigid_body()", "Returns whether the current attached object has a Rigid Body component."},
    {"object.has_collider", "object.has_collider()", "Returns whether the current attached object has a Collider component."},
    {"new_vector3", "new_vector3(x, y, z)", "Creates a 3D vector with x, y, z components."},
    {"vector4", "vector4(r, g, b, a)", "Creates an RGBA color vector with r, g, b, a components."}
};

const std::vector<std::string> LuaKeywords = {
    "and", "break", "do", "else", "elseif", "end", "false", "for", "function",
    "goto", "if", "in", "local", "nil", "not", "or", "repeat", "return",
    "then", "true", "until", "while"
};

const std::vector<std::string> LuaBuiltins = {
    "assert", "error", "getmetatable", "ipairs", "next", "pairs", "pcall",
    "rawequal", "rawget", "rawlen", "rawset", "select", "setmetatable",
    "tonumber", "tostring", "type", "xpcall"
};

const std::vector<std::string> LuaMath = {
    "math.abs", "math.acos", "math.asin", "math.atan", "math.ceil", "math.cos",
    "math.deg", "math.exp", "math.floor", "math.fmod", "math.huge", "math.log",
    "math.max", "math.maxinteger", "math.min", "math.mininteger", "math.modf",
    "math.pi", "math.rad", "math.random", "math.randomseed", "math.sin",
    "math.sqrt", "math.tan", "math.tointeger", "math.type", "math.ult"
};

const std::vector<std::string> LuaString = {
    "string.byte", "string.char", "string.find", "string.format", "string.gmatch",
    "string.gsub", "string.len", "string.lower", "string.match", "string.pack",
    "string.packsize", "string.rep", "string.reverse", "string.sub", "string.unpack",
    "string.upper"
};

const std::vector<std::string> LuaTable = {
    "table.concat", "table.insert", "table.move", "table.pack", "table.remove",
    "table.sort", "table.unpack"
};

const std::vector<std::string> LuaUtf8 = {
    "utf8.char", "utf8.charpattern", "utf8.codepoint", "utf8.codes", "utf8.len",
    "utf8.offset"
};

ImU32 Color(float red, float green, float blue) {
    return IM_COL32(
        static_cast<int>(red * 255.0f),
        static_cast<int>(green * 255.0f),
        static_cast<int>(blue * 255.0f), 255);
}

}

LuaCodeEditor::LuaCodeEditor() {
    // Configure the Lua language definition once per editor document.
    TextEditor::LanguageDefinition language = TextEditor::LanguageDefinition::Lua();
    for (const LuaApiEntry& api : ApiEntries) {
        const std::size_t separator = api.label.find('.');
        const std::string identifier = separator == std::string::npos
            ? api.label : api.label.substr(separator + 1);
        language.mIdentifiers[identifier] = {
            TextEditor::Coordinates(0, 0), api.signature + "\n" + api.description
        };
    }
    m_editor.SetLanguageDefinition(language);
    m_editor.SetTabSize(4);
    m_editor.SetShowWhitespaces(false);

    TextEditor::Palette palette = TextEditor::GetDarkPalette();
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::Default)] = Color(0.88f, 0.90f, 0.94f);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::Keyword)] = Color(0.76f, 0.60f, 0.98f);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::Number)] = Color(0.95f, 0.70f, 0.45f);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::String)] = Color(0.62f, 0.79f, 0.58f);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::CharLiteral)] = Color(0.62f, 0.79f, 0.58f);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::Identifier)] = Color(0.80f, 0.84f, 0.90f);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::KnownIdentifier)] = Color(0.45f, 0.75f, 0.89f);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::Comment)] = Color(0.48f, 0.54f, 0.59f);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::MultiLineComment)] = Color(0.48f, 0.54f, 0.59f);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::Background)] = Color(0.075f, 0.082f, 0.098f);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::Cursor)] = Color(0.88f, 0.90f, 0.94f);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::Selection)] = IM_COL32(105, 91, 174, 150);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::LineNumber)] = Color(0.40f, 0.45f, 0.51f);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::CurrentLineFill)] = IM_COL32(255, 255, 255, 10);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::CurrentLineFillInactive)] = IM_COL32(255, 255, 255, 5);
    palette[static_cast<std::size_t>(TextEditor::PaletteIndex::CurrentLineEdge)] = IM_COL32(139, 120, 246, 90);
    m_editor.SetPalette(palette);

    // Set up completion callback for below-cursor positioning (VS Code behavior)
    m_editor.SetCompletionCallback([this](const TextEditor::Coordinates& cursor_coordinate) -> bool {
        // Get the text under the cursor to determine context
        std::string word = m_editor.GetWordUnderCursor();
        if (word.empty()) return false;

        // Get candidates based on the word
        auto candidates = CompletionCandidates(word);
        if (candidates.empty()) return false;

        // Open completion popup positioned below cursor (VS Code behavior)
        // Get the viewport position and convert editor cursor to screen position
        ImGuiViewport* viewport = ImGui::GetMainViewport();
        // Position below the cursor, including x-offset within the line
        ImVec2 cursor_screen_pos = viewport->Pos + ImVec2(
            cursor_coordinate.mColumn * m_editor.GetFontSize(),
            cursor_coordinate.mLine * m_editor.GetFontSize()
        );
        // Open popup at position below the cursor
        ImGui::OpenPopup("##lua_completion");
        ImGui::SetNextWindowPos(cursor_screen_pos + ImVec2(0, m_editor.GetFontSize()), ImGuiCond_Once);
        ImGui::SetNextWindowSize(ImVec2(200, m_editor.GetFontSize() * static_cast<float>(candidates.size())), ImGuiCond_Once);

        // Show the popup
        if (ImGui::BeginPopup("##lua_completion")) {
            // Sort and display candidates
            std::sort(candidates.begin(), candidates.end());
            candidates.erase(std::unique(candidates.begin(), candidates.end()), candidates.end());

            for (const auto& candidate : candidates) {
                // Check if this is a keyword, API entry, etc.
                if (ImGui::Selectable(candidate.c_str())) {
                    // Insert the completed word at cursor position
                    m_editor.SetCursorPos(cursor_coordinate);
                    m_editor.InsertText(candidate);
                    ImGui::EndPopup();
                    return true;
                }
            }
            ImGui::EndPopup();
        }
        return true;
    });
}

TextEditor& LuaCodeEditor::Widget() {
    return m_editor;
}

const TextEditor& LuaCodeEditor::Widget() const {
    return m_editor;
}

const std::vector<LuaApiEntry>& LuaCodeEditor::ApiReference() {
    return ApiEntries;
}

std::vector<std::string> LuaCodeEditor::CompletionCandidates(const std::string& context) {
    std::vector<std::string> candidates;
    const std::vector<std::string>* source = nullptr;
    if (context == "game.") {
        source = nullptr;
        for (const LuaApiEntry& api : ApiEntries) {
            if (api.label.rfind(context, 0) == 0) candidates.push_back(api.label.substr(context.size()));
        }
    } else if (context == "input.") {
        for (const LuaApiEntry& api : ApiEntries) {
            if (api.label.rfind(context, 0) == 0) candidates.push_back(api.label.substr(context.size()));
        }
    } else if (context == "math.") {
        source = &LuaMath;
        for (const std::string& entry : *source) candidates.push_back(entry.substr(context.size()));
    } else if (context == "object.") {
        for (const LuaApiEntry& api : ApiEntries) {
            if (api.label.rfind(context, 0) == 0) candidates.push_back(api.label.substr(context.size()));
        }
    } else if (context == "string." || context == "table." || context == "utf8.") {
        const std::vector<std::string>& library =
            context == "string." ? LuaString : (context == "table." ? LuaTable : LuaUtf8);
        for (const std::string& entry : library) candidates.push_back(entry.substr(context.size()));
    } else if (context.empty()) {
        candidates = LuaKeywords;
        candidates.insert(candidates.end(), LuaBuiltins.begin(), LuaBuiltins.end());
        for (const LuaApiEntry& api : ApiEntries) {
            if (api.label.find('.') == std::string::npos) candidates.push_back(api.label);
        }
        candidates.push_back("game");
        candidates.push_back("input");
        candidates.push_back("math");
        candidates.push_back("object");
        candidates.push_back("string");
        candidates.push_back("table");
        candidates.push_back("utf8");
    }
    std::sort(candidates.begin(), candidates.end());
    candidates.erase(std::unique(candidates.begin(), candidates.end()), candidates.end());
    return candidates;
}

}