@echo off
echo ========================================
echo Compilando Proyecto Educativo
echo ========================================

if not exist build mkdir build
cd build

echo Configurando CMake...
cmake .. -G "MinGW Makefiles" 2>nul || cmake .. -G "Visual Studio 17 2022" 2>nul || cmake ..

if %ERRORLEVEL% NEQ 0 (
    echo Error al configurar CMake
    pause
    exit /b 1
)

echo Compilando...
cmake --build . --config Release

if %ERRORLEVEL% NEQ 0 (
    echo Error al compilar
    pause
    exit /b 1
)

echo.
echo ========================================
echo Compilacion exitosa!
echo ========================================
echo.
echo Para ejecutar el programa:
echo   cd build
echo   WoWFarmEducational.exe
echo.
pause

