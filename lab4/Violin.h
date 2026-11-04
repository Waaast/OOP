#ifndef VIOLIN_H
#define VIOLIN_H

#include "StringInstrument.h"

class Violin : public StringInstrument
{
public:
    Violin(int stringCount, const double* tensions);

    void play() override;
    void tune() override;
    std::string getType() const override;
};

#endif