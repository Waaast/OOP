#ifndef FLUTE_H
#define FLUTE_H

#include "WindInstrument.h"

class Flute : public WindInstrument
{
public:
    Flute(double diaphragm, const std::string& material);

    void play() override;
    std::string getType() const override;
};

#endif