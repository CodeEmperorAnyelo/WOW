@echo off
cd build
if exist Release\WoWFarmEducational.exe (
    cd Release
    WoWFarmEducational.exe
) else if exist WoWFarmEducational.exe (
    WoWFarmEducational.exe
) else (
    echo Error: Ejecutable no encontrado. Ejecuta build.bat primero.
    pause
)

