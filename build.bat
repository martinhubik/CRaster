
@echo off
setlocal

echo =====================================
echo         CRaster Build System
echo =====================================

REM Check compiler availability
where cl.exe >nul 2>&1

if errorlevel 1 (
    echo ERROR: cl.exe not found.
    echo Run this script from a Visual Studio Developer Command Prompt.
    exit /b 1
)

REM Configuration
set PROJECT_DIR=CRaster_Pre-Alpha
set BUILD_DIR=build
set OUTPUT_DIR=%BUILD_DIR%\bin
set OBJECT_DIR=%BUILD_DIR%\obj

REM Create build directories
if not exist "%OUTPUT_DIR%" mkdir "%OUTPUT_DIR%"
if not exist "%OBJECT_DIR%" mkdir "%OBJECT_DIR%"

REM Compile and link
cl.exe /nologo /std:c++20 /EHsc /W4 /O2 ^
    /I"%PROJECT_DIR%" ^
    "%PROJECT_DIR%\main.cpp" ^
    "%PROJECT_DIR%\Bitmap\Bitmap.cpp" ^
    "%PROJECT_DIR%\Writers\BitmapWriter.cpp" ^
    /Fo"%OBJECT_DIR%\\" ^
    /Fe"%OUTPUT_DIR%\CRaster.exe"

if errorlevel 1 (
    echo.
    echo BUILD FAILED.
    exit /b 1
)

echo.
echo BUILD SUCCESSFUL.
echo Output: %OUTPUT_DIR%\CRaster.exe

endlocal