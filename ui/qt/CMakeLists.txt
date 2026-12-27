cmake_minimum_required(VERSION 3.16)

project(BusTicketGUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

qt_standard_project_setup()

set(CORE_SOURCES
    ../../src/models/person/Person.cpp
    ../../src/models/person/Passenger.cpp
    ../../src/models/person/Account.cpp
    ../../src/models/bus/Bus.cpp
    ../../src/models/bus/CityBus.cpp
    ../../src/models/bus/IntercityBus.cpp
    ../../src/models/route/Route.cpp
    ../../src/models/route/Trip.cpp
    ../../src/models/ticket/Ticket.cpp
    ../../src/models/ticket/CityBusTicket.cpp
    ../../src/models/ticket/IntercityBusTicket.cpp
    ../../src/managers/BusManager.cpp
    ../../src/managers/RouteManager.cpp
    ../../src/managers/TripManager.cpp
    ../../src/managers/TicketManager.cpp
    ../../src/managers/AccountManager.cpp
    ../../src/managers/FileManager.cpp
)

set(GUI_SOURCES
    main.cpp
    MainWindow.cpp
    MainWindow.h
    MainWindow_Booking.cpp
    MainWindow_Admin.cpp
    UiWidgets.h
    UiWidgets.cpp
    resources.qrc
)

qt_add_executable(BusTicketGUI
    ${CORE_SOURCES}
    ${GUI_SOURCES}
)

target_include_directories(BusTicketGUI PRIVATE
    ../../include
    .
)

target_link_libraries(BusTicketGUI PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)
