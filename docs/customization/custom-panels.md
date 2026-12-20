# Custom Panels

Custom editor panels require editing `Application::Run` or extracting UI code
from it into a new helper/class.

## Pattern

```cpp
ImGui::Begin("My Panel");
ImGui::Text("Panel content");
ImGui::End();
```

Call it inside the main frame loop after `rlImGuiBegin`.

## Persist visibility

There is no generic panel registry. To persist panel visibility, add a boolean
to `EditorLayoutSettings`, JSON load/save code, and reset behavior.
