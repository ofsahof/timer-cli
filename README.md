# CLI Timer App

A lightweight, cross-platform command-line timer tool written in C. It persists the timer state, allowing you to pause, resume, and track time across terminal sessions.

## Features
- **Persistency:** Saves timer state to the user's home directory (hidden file on Linux).
- **Cross-Platform:** Works seamlessly on Linux and Windows.
- **Precision:** Tracks duration in seconds with Epoch timestamps.
- **Easy Build:** Includes automation scripts for CMake.

## Installation & Build

### Linux / macOS
You can use the provided helper script to build and install the tool.

```bash
# 1. Give execution permission
chmod +x build.sh

# 2. Build and Install (Requires sudo)
./build.sh --install
```

### Windows
You can use the batch script to build the project.

```cmd
build.bat --install
```

### Manual Build (CMake)
If you prefer building manually:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Usage

Once installed, you can use the `timer` command from anywhere in your terminal.

| Command | Description |
| :--- | :--- |
| `timer start` | Starts the timer. If paused, resumes from where it left off. |
| `timer stop` | Pauses the timer and saves the accumulated duration. |
| `timer status` | Shows the current status and total elapsed time without stopping. |
| `timer reset` | Clears the timer history and resets duration to zero. |

## Project Structure

- `timer.c`: Main source code.
- `CMakeLists.txt`: CMake build configuration.
- `build.sh`: Build automation script for Linux.
- `build.bat`: Build automation script for Windows.

## License

This project is open-source and available under the MIT License.