# Custom Tools

Viewport tools are implemented with local variables and mouse picking code in
`Application::Run`.

The existing `GizmoMode` enum supports:

- Translate
- Rotate
- Scale

Adding a tool requires:

1. Adding a tool mode or enum value.
2. Drawing it in the viewport.
3. Picking its hit regions.
4. Processing mouse drag state.
5. Updating the selected object or editor state.

There is no plugin or tool extension API.
