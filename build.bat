@echo off
setlocal

:: Usage: build.bat [--clean] [--install]

:: 1. Check for --clean flag to remove the existing build directory
echo %* | find "--clean" >nul
if %errorlevel%==0 (
    echo [INFO] Cleaning up old build files...
    if exist build rmdir /s /q build
)

:: 2. Create build directory and enter it
if not exist build mkdir build
cd build

:: 3. Configure and Build
echo [INFO] Configuring with CMake...
cmake ..
if %errorlevel% neq 0 exit /b %errorlevel%

echo [INFO] Starting build process...
cmake --build . --config Release
if %errorlevel% neq 0 exit /b %errorlevel%

:: 4. Check for --install flag to install to the system
echo %* | find "--install" >nul
if %errorlevel%==0 (
    echo [INFO] Installing to system (Admin privileges might be required)...
    cmake --install .
    if %errorlevel%==0 (
        echo [SUCCESS] Installation complete.
    )
) else (
    echo [SUCCESS] Build complete.
    echo To run the app: build\Debug\timer.exe
    echo To install:     build.bat --install
)

endlocal