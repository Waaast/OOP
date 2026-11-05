#ifndef STRING_INSTRUMENT_H
#define STRING_INSTRUMENT_H

#include "MusicalInstrument.h"

class StringInstrument : public MusicalInstrument
{
private:
    int stringCount;
    double* tensions;

public:
    StringInstrument(int stringCount, const double* tensions);
    StringInstrument(const StringInstrument& other);
    StringInstrument& operator=(const StringInstrument& other);
    ~StringInstrument() override;

    void tune() override;

    double getTension(int index) const;
};

#endif