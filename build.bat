@echo off
chcp 65001 > nul
echo ======================================================
echo    BIEN DICH DO AN PBL2: QUAN LY BAN VE XE BUS (CONSOLE)
echo ======================================================

where g++ >nul 2>nul || set PATH=C:\Users\ASUS\Downloads\winlibs-x86_64-posix-seh-gcc-12.1.0-mingw-w64msvcrt-10.0.0-r3\mingw64\bin;C:\Qt\Tools\mingw1310_64\bin;%PATH%

set CORE_SRCS=src/main.cpp src/models/person/Person.cpp src/models/person/Passenger.cpp src/models/person/Staff.cpp src/models/person/Account.cpp src/models/bus/Bus.cpp src/models/bus/CityBus.cpp src/models/bus/IntercityBus.cpp src/models/route/Route.cpp src/models/route/Trip.cpp src/models/ticket/Ticket.cpp src/models/ticket/CityBusTicket.cpp src/models/ticket/IntercityBusTicket.cpp src/managers/BusManager.cpp src/managers/RouteManager.cpp src/managers/TripManager.cpp src/managers/TicketManager.cpp src/managers/AccountManager.cpp src/managers/FileManager.cpp
set UI_SRCS=ui/console/ConsoleUI.cpp

taskkill /F /IM app.exe >nul 2>nul

g++ -std=c++11 -Iinclude -Iui/console %CORE_SRCS% %UI_SRCS% -o app.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo [THANH CONG] Chuong trinh da duoc bien dich thanh: app.exe
    echo Ban co the chay truc tiep file app.exe!
) else (
    echo.
    echo [THAT BAI] Co loi xay ra trong qua trinh bien dich!
)
echo ======================================================
pause
