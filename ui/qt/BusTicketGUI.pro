QT += core gui widgets

CONFIG += c++11

TARGET = BusTicketGUI
TEMPLATE = app

INCLUDEPATH += ../../include
INCLUDEPATH += .

SOURCES += \
    ../../src/models/person/Person.cpp \
    ../../src/models/person/Passenger.cpp \
    ../../src/models/person/Staff.cpp \
    ../../src/models/person/Account.cpp \
    ../../src/models/bus/Bus.cpp \
    ../../src/models/bus/CityBus.cpp \
    ../../src/models/bus/IntercityBus.cpp \
    ../../src/models/route/Route.cpp \
    ../../src/models/route/Trip.cpp \
    ../../src/models/ticket/Ticket.cpp \
    ../../src/models/ticket/CityBusTicket.cpp \
    ../../src/models/ticket/IntercityBusTicket.cpp \
    ../../src/managers/BusManager.cpp \
    ../../src/managers/RouteManager.cpp \
    ../../src/managers/TripManager.cpp \
    ../../src/managers/TicketManager.cpp \
    ../../src/managers/AccountManager.cpp \
    ../../src/managers/FileManager.cpp \
    main.cpp \
    MainWindow.cpp

HEADERS += \
    MainWindow.h

RESOURCES += \
    resources.qrc
