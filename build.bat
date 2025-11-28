@echo off
echo Building Inventory System Project...

:: Create build directory if it doesn't exist
if not exist "build" mkdir build
cd build

:: Configure with CMake
cmake ..
if %errorlevel% neq 0 (
    echo CMake configuration failed!
    exit /b 1
)

:: Build the project
cmake --build .
if %errorlevel% neq 0 (
    echo Build failed!
    exit /b 1
)

cd ..

:: Create release directory
if not exist "release" mkdir release

:: Copy binary to release (handle different build configurations)
if exist "build\Release\inventory.exe" (
    copy build\Release\inventory.exe release\
) else if exist "build\inventory.exe" (
    copy build\inventory.exe release\
) else if exist "build\inventory" (
    copy build\inventory release\
)

:: Copy documentation files
copy LICENSE release\
copy README.md release\
copy RELEASE_NOTES.md release\

:: Create zip archive
powershell -Command "Compress-Archive -Path release\* -DestinationPath release.zip -Force"

echo Build completed successfully!
echo Archive created: release.zip
echo Inventory System is ready for distribution!
pause