#ifndef GUITAR_H
#define GUITAR_H

#include "StringInstrument.h"

class Guitar : public StringInstrument
{
public:
    Guitar(int stringCount, const double* tensions);

    void play() override;
    std::string getType() const override;
};

#endif