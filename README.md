# Mini File Manager

A lightweight terminal-based file manager written in C++ using `std::filesystem` and `ncurses`.

The project started as a simple C++ filesystem exercise and has gradually evolved into an interactive terminal user interface.

## Current Version

**v0.7.0**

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
- Create files from the TUI
- Create directories from the TUI
- Rename files and directories
- Delete files and empty directories
- Prevent deletion of non-empty directories
- Prevent duplicate file and directory names
- Operation confirmation dialogs
- Cancel operations with `ESC`
- Filesystem error handling
- C++17 filesystem support
- CMake build system

## Controls

| Key | Action |
|---|---|
| `UP` / `DOWN` | Select an item |
| `ENTER` | Open directory |
| `N` | Create a new file |
| `D` | Create a new directory |
| `R` | Rename selected item |
| `DELETE` | Delete selected item |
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
├── scripts/
│   ├── install_arch.sh
│   ├── install_debian.sh
│   └── install_windows.ps1
│
├── src/
│   ├── main.cpp
│   ├── FileManager.cpp
│   ├── FileManager.hpp
│   ├── UI.cpp
│   └── UI.hpp
│
├── .gitignore
├── CMakeLists.txt
├── LICENSE
└── README.md
```

## Project Status

The project is currently under active development.
Version 0.6.0 introduced the ncurses terminal user interface.
Version 0.6.5 improved the interface with colors, item information, and better terminal compatibility.
Version 0.6.6 introduced a scrollable file list for directories containing many entries.
Version 0.7.0 introduced interactive file operations directly from the terminal user interface, including creating, renaming, and deleting files and directories.
The project will continue to evolve with more advanced file management features and improved cross-platform support.

## Roadmap

- Copy files and directories
- Move files and directories
- File search
- Improved navigation
- Multiple panels
- File information and metadata
- Windows support improvements
- Additional filesystem operations

## License

This project is licensed under the MIT License.
See the LICENSE file for more information.