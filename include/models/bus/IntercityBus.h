#ifndef INTERCITY_BUS_H
#define INTERCITY_BUS_H

#include "Bus.h"

class IntercityBus : public Bus {
private:
    bool hasAirConditioner;
    bool hasLuggageCompartment;
    int totalSeats;

public:
    IntercityBus();
    IntercityBus(const std::string& busPlate, const std::string& driverName,
                 int totalSeats, bool hasAC, bool hasLuggage);
    virtual ~IntercityBus();

    bool getHasAirConditioner() const;
    void setHasAirConditioner(bool hasAC);

    bool getHasLuggageCompartment() const;
    void setHasLuggageCompartment(bool hasLuggage);

    int getTotalSeats() const;
    void setTotalSeats(int seats);

    virtual std::string getSummary() const override;
};

#endif
