# CSOPESY Desktop-Style OS Mockup

## Short Description
This repository contains a **Desktop-Style OS Mockup** developed for **CSOPESY (Semi-Major Output 2)**. The project simulates a real-time minimal operating system shell and graphical desktop environment. Built on top of the **GLFW + OpenGL 3 + Dear ImGui** stack, it features a compositor layout that manages a full-screen desktop background, real-time system clock, graceful shutdown button (**PWR**), fixed taskbar navigation, and a Windows-style Task Manager with process CPU and memory monitoring statistics.

---

## Entry Point File
* **Main Entry File:** ```src/main.cpp```

  The `main()` function is located inside `src/main.cpp`. This file initializes GLFW, configures the OpenGL 3 context, sets up Dear ImGui, handles event loops, and manages the application lifecycle.

---

## Group Members
* **Nono, Alec Marx**
* **Ponce, Jean Rondel**
* **Obregon, Sian Ysabelle**
* **Sy, Prince Matthew**

---

## Included & Required Libraries

### Present Dependencies (`/dependencies`)
1. **[Dear ImGui](https://github.com/ocornut/imgui)** (`dependencies/imgui/`)
   * Bloat-free immediate mode graphical user interface library for C++. Handles UI window composition, taskbar buttons, Task Manager tables, widgets, and draw commands.
2. **[GLFW 3](https://www.glfw.org/)** (`dependencies/glfw/`)
   * Cross-platform library for window creation, OpenGL graphics context handling, and user input management (keyboard/mouse).
3. **OpenGL 3 & Windows Graphics Libraries** (`-lopengl32`, `-lgdi32`)
   * Hardware-accelerated rendering pipeline used by the Dear ImGui OpenGL3 backend (`imgui_impl_opengl3`).

### Additional Required Library
* **`stb_image.h`** (`dependencies/stb/`)
  * **Purpose:** Single-file public domain image decoding library for loading external image formats (e.g. `.png`, `.jpg`) into OpenGL textures for desktop wallpapers and icon assets.
  * **Justification & Documentation:** Refer to the official [Dear ImGui Wiki: Image Loading and Displaying Examples](https://github.com/ocornut/imgui/wiki/Image-Loading-and-Displaying-Examples) for detailed instructions on integrating image textures into ImGui.

---

## Setup Instructions

### Prerequisites
* **Operating System:** Windows 10 / 11 (or Linux/macOS with equivalent GCC toolchain)
* **Compiler:** C++17 compatible compiler (e.g., **MinGW-w64 / g++** via MSYS2 or WinLibs)
* **IDE / Editor:** Visual Studio Code (with C/C++ Extension Pack installed)

### Setup Procedure
1. Clone or extract the project repository to your working environment:
   ```bash
   git clone <repository-url>
   cd Desktop_Style_OS_Mockup
   ```
2. Ensure the file structure matches the following layout:
   ```text
   Desktop_Style_OS_Mockup/
   ├── .vscode/             # Build tasks and debugging settings
   ├── assets/              # Wallpapers, icons, and static media
   ├── bin/                 # Compiled executable binaries (app.exe)
   ├── dependencies/
   │   ├── glfw/            # GLFW headers and library files
   │   └── imgui/           # Dear ImGui core & backend source files
   │   └── stb/             # Header-only image loader
   ├── src/                 # Project source code
   │   ├── core/            # System compositor logic
   │   ├── views/           # UI window screens (Desktop, Taskbar, Task Manager)
   │   └── main.cpp         # Main entry point file
   └── README.md            # Documentation
   ```

---

## Build and Run Commands

### 1. Build using `g++` (Terminal / Command Prompt)

Run the compilation command from the root project directory:

```bash
g++ -std=c++17 -g src/main.cpp src/core/TextureLoader.cpp src/views/DesktopView.cpp src/views/TaskbarView.cpp src/views/BootView.cpp src/views/BiosView.cpp src/views/NotepadView.cpp src/views/TaskManagerView.cpp src/views/CalculatorView.cpp src/views/PaintView.cpp dependencies/imgui/imgui.cpp dependencies/imgui/imgui_draw.cpp dependencies/imgui/imgui_tables.cpp dependencies/imgui/imgui_widgets.cpp dependencies/imgui/imgui_demo.cpp dependencies/imgui/backends/imgui_impl_glfw.cpp dependencies/imgui/backends/imgui_impl_opengl3.cpp -Isrc -Idependencies/glfw/include -Idependencies/stb -Idependencies/imgui -Idependencies/imgui/backends -Ldependencies/glfw/lib -lglfw3 -lopengl32 -lgdi32 -o bin/app.exe
```

### 2. Build using VS Code
1. Open the repository folder in VS Code.
2. Press `Ctrl + Shift + B` (or select **Terminal -> Run Build Task**).
3. Choose **"Build CSOPESY Desktop"** or **"C/C++: g++.exe build active file"**.

### 3. Running the Application

Execute the generated binary located in the `bin/` directory:

**PowerShell / Windows Command Prompt:**
```powershell
.\bin\app.exe
```

**Bash / Linux / macOS:**
```bash
./bin/app.exe
```

---

## Checklist of OS Features & Requirements

* **Desktop Environment:**
  * Full-screen base layer application window.
  * Customizable wallpaper (solid gradient, ImGui draw commands, or loaded image texture).
  * Real-time clock displaying current time updated every frame in a fixed corner.
  * **PWR** shutdown button to exit the application cleanly.
* **Taskbar:**
  * Fixed panel displaying system functions and quick access buttons.
  * Contains 3 clickable icon buttons: 2 opening unique UI placeholder screens, and 1 launching the Task Manager.
* **Task Manager:**
  * Windows-style Task Manager containing process list tables with CPU % and memory footprint monitoring.

## Notepad and Task Manager

Open either app from its taskbar button or the Start menu. Clicking its taskbar button again focuses the existing window. Both windows can be moved, resized, and closed.

Notepad supports multiline editing and Clear with confirmation, with character and line counts. Notes persist when the window is reopened in the same session; they are not saved to disk.

Task Manager displays a Processes table with dummy PID, CPU percentage, and memory values, plus totals. The Notepad process appears only while Notepad is open. These are simulated values, not host system measurements.

Calculator and Paint also launch from the Start menu or taskbar and appear as simulated processes while open. Calculator supports decimal arithmetic, sign changes, backspace, clear, and division-by-zero errors; chained operations run left to right. Paint supports freehand drawing, a color picker, brush size, eraser, Undo, and Clear with confirmation. Artwork persists when reopened during the session and is not saved to disk.
