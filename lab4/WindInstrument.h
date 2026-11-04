#ifndef WIND_INSTRUMENT_H
#define WIND_INSTRUMENT_H

#include "MusicalInstrument.h"

class WindInstrument : public MusicalInstrument
{
private:
    double diaphragm;
    std::string material;

public:
    WindInstrument(double diaphragm, const std::string& material);

    void tune() override;
};

#endif