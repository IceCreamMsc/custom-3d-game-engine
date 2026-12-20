# First Project

In this engine, the project is the repository or working directory containing
the scene and asset folders. It is not a separate project package.

## Recommended layout

```text
project-root/
  Assets/
    Scenes/
    Fonts/
  Scripts/
  Builds/
  Engine/
  Source/
```

## Create folders

Use the bottom Content Browser:

1. Navigate to the project root or an existing folder.
2. Click **+ Folder**.
3. Enter a folder name.
4. Confirm creation.

## Create scripts

Use **+ Lua Script** in the Content Browser, or right-click an object and choose
**Add Lua Script**.

Lua script files are ordinary project files and are not embedded in C++ code.

## Import files

Use **Import...** in the Content Browser. The implementation copies one existing
source file into the currently displayed project folder.

It does not convert or register assets for a separate asset database.
