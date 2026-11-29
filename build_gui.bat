@echo off
chcp 65001 > nul
echo ======================================================
echo    BIEN DICH GIAO DIEN DO HOA QT CHO PBL2
echo ======================================================

set PATH=C:\Qt\6.12.0\mingw_64\bin;C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;%PATH%

subst P: /d >nul 2>nul
subst P: "%~dp0." >nul 2>nul

if exist P:\ (
    cd /d "P:\ui\qt"
) else (
    cd /d "%~dp0ui\qt"
)
cmake -B build -G "Ninja" -DCMAKE_PREFIX_PATH="C:/Qt/6.12.0/mingw_64"
cmake --build build

if %ERRORLEVEL% EQU 0 (
    echo.
    echo [THANH CONG] Da bien dich xong ui\qt\build\BusTicketGUI.exe!
    echo Ban co the chay file run_gui.bat de mo giao dien!
) else (
    echo.
    echo [LOI] Bien dich that bai!
)
echo ======================================================
pause
