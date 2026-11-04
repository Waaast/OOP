#ifndef MUSICAL_INSTRUMENT_H
#define MUSICAL_INSTRUMENT_H

#include <string>

class MusicalInstrument
{
public:
    virtual ~MusicalInstrument() = default;

    virtual void play() = 0;
    virtual void tune() = 0;
    virtual std::string getType() const = 0;
};

#endif