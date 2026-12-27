#ifndef BUS_H
#define BUS_H

#include <string>

enum class BusType {
    CITY,
    INTERCITY
};

class Bus {
protected:
    std::string busPlate;
    std::string driverName;
    int totalCapacity;
    BusType type;

public:
    Bus();
    Bus(const std::string& busPlate, const std::string& driverName,
        int totalCapacity, BusType type);
    virtual ~Bus();

    std::string getBusPlate() const;
    void setBusPlate(const std::string& busPlate);

    std::string getDriverName() const;
    void setDriverName(const std::string& driverName);

    int getTotalCapacity() const;
    void setTotalCapacity(int capacity);

    BusType getType() const;

    virtual std::string getSummary() const = 0;
};

#endif
