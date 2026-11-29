@echo off
cd /d "%~dp0"
if exist "ui\qt\build\BusTicketGUI.exe" (
    start "" "ui\qt\build\BusTicketGUI.exe"
) else (
    echo [LOI] Khong tim thay file ui\qt\build\BusTicketGUI.exe!
    pause
)
