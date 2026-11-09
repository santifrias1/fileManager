# Mini File Manager

A lightweight terminal-based file manager written in **C++17**, using
`std::filesystem`, `ncurses`, and CMake.

The project started as a C++ filesystem exercise and has gradually
evolved into an interactive terminal application. It is designed with
**Linux and Windows portability in mind**, while full Windows terminal
support remains a work in progress.

## Current Version

**v0.7.0**

## Features

-   Browse and navigate the filesystem
-   Open directories with `Enter`
-   Return to the parent directory with `Backspace`
-   Identify files and directories
-   Display information about the selected item
-   Display file size
-   Colored terminal interface
-   Scrollable file list
-   Create files from the TUI
-   Create directories from the TUI
-   Rename files and directories
-   Delete files and empty directories
-   Prevent deletion of non-empty directories
-   Prevent duplicate names when creating files or directories
-   Confirmation and message dialogs
-   Cancel text-entry dialogs with `ESC`
-   Handle filesystem deletion errors without terminating the
    application
-   C++17 filesystem support
-   CMake build system

## Controls

  Key                 Action
  ------------------- ------------------------
  `UP` / `DOWN`       Select an item
  `ENTER`             Open directory
  `BACKSPACE`         Go to parent directory
  `N`                 Create a new file
  `D`                 Create a new directory
  `R`                 Rename selected item
  `DELETE` / `SUPR`   Delete selected item
  `Q`                 Quit

In text dialogs, press `ENTER` to confirm or `ESC` to cancel. In the
delete confirmation dialog, press `Y` to confirm or `N` to cancel.

## Technologies

-   C++17
-   `std::filesystem`
-   `ncurses`
-   CMake

## Platform Support

The project is designed to target both **Linux and Windows**.

-   **Linux:** the current development environment and primary tested
    target, using `ncurses`.
-   **Windows:** a target platform for the project. Full support
    requires configuring a compatible terminal library (such as
    PDCurses) and validating the build and keyboard behavior on Windows.

The filesystem layer uses standard C++17 facilities where possible.
Platform-specific behavior and terminal compatibility will be addressed
as development progresses.

## Requirements

-   A C++17-compatible compiler
-   CMake
-   `ncurses` on supported Unix-like environments
-   A terminal capable of handling the application's interactive
    interface

For Windows, a compatible curses implementation and the corresponding
CMake configuration will be required once Windows support is completed.

## Build on Linux

Clone the repository:

``` bash
git clone git@github.com:santifrias1/fileManager.git
cd fileManager
```

Configure the project:

``` bash
cmake -S . -B build
```

Build:

``` bash
cmake --build build
```

Run (if the executable is generated in `build/`):

``` bash
./build/MiniFileManager
```

The exact executable location may depend on the CMake generator and
project configuration.

## Build on Windows

Windows support is part of the project's portability goal, but the
complete Windows build process has not yet been verified.

A future Windows setup will need:

1.  A C++17-compatible toolchain, such as MSVC or MinGW.
2.  CMake.
3.  A compatible terminal library, such as PDCurses, or an adapted UI
    backend.
4.  A Windows-specific build and test procedure documented after
    validation.

Do not assume that the current `ncurses` setup can be compiled unchanged
on Windows.

## Project Structure

``` text
MiniFileManager/
├── docs/
│   ├── DOCUMENTACION.md
│   └── FLUJO_DE_TRABAJO.md
├── src/
│   ├── main.cpp
│   ├── FileManager.cpp
│   ├── FileManager.hpp
│   ├── UI.cpp
│   └── UI.hpp
├── CMakeLists.txt
├── .gitignore
├── LICENSE
└── README.md
```

The `build/` directory is generated during compilation and should not be
committed to the repository.

## Project Status

The project is under active development.

-   **v0.6.0:** introduced the `ncurses` terminal interface.
-   **v0.6.5:** improved colors, selected-item information, and terminal
    compatibility.
-   **v0.6.6:** added a scrollable file list.
-   **v0.7.0:** introduced interactive file operations: create, rename,
    and delete files and directories.

See [DOCUMENTACION.md](docs/DOCUMENTACION.md) for the complete development
history, architecture, implemented features, technical decisions, and
roadmap.

## Roadmap

-   Copy files and directories
-   Move files and directories
-   File and directory search
-   Improved navigation
-   Extended file metadata
-   Multiple panels
-   Complete and tested Windows support
-   Additional filesystem operations

## Contributing and Development

For the recommended development process, commit conventions, version
tags, releases, and repository migration instructions, see
[FLUJO_DE_TRABAJO.md](docs/FLUJO_DE_TRABAJO.md).

## License

This project is licensed under the BSD 3-Clause License.

See the [LICENSE](LICENSE) file for more information.