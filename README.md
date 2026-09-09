# Mini File Manager

A lightweight terminal-based file manager written in C++ using `std::filesystem` and `ncurses`.

The project started as a simple C++ filesystem exercise and has gradually evolved into an interactive terminal user interface.

## Current Version

**v0.6.6**

## Features

- Browse directories
- Navigate through the filesystem
- Open directories with `Enter`
- Go back to the parent directory with `Backspace`
- File and directory identification
- Selected item information
- File size display
- Colored terminal interface
- Scrollable file list
- C++17 filesystem support
- CMake build system

## Controls

| Key | Action |
|---|---|
| `UP` / `DOWN` | Select an item |
| `ENTER` | Open directory |
| `BACKSPACE` | Go to parent directory |
| `Q` | Quit |

## Requirements

- C++17 or newer
- CMake
- ncurses
- A Unix-like operating system

## Build

Clone the repository:

```bash
git clone git@github.com:santifrias1/MiniFileManager.git
cd MiniFileManager
```

Create a build directory:

```bash
mkdir build
cd build
```

Configure the project:

```bash
cmake ..
```

Build the project:

```bash
cmake --build .
```

Run the file manager:

```bash
./MiniFileManager
```

## Project Structure

```text
MiniFileManager/
├── src/
│   ├── main.cpp
│   ├── FileManager.cpp
│   ├── FileManager.hpp
│   ├── UI.cpp
│   └── UI.hpp
│
├── CMakeLists.txt
├── .gitignore
├── LICENSE
└── README.md
```

## Project Status

The project is currently under active development.
Version 0.6.0 introduced the ncurses terminal user interface.

Since then, the interface has been improved with colors, item information, and a scrollable file list.

## Roadmap

- Create files from the TUI
- Create directories from the TUI
- Rename files and directories
- Delete files and directories
- Copy files
- Move files
- File search
- Improved navigation
- Multiple panels
- Windows support improvements

## License

This project is licensed under the MIT License.

See the LICENSE file for more information.