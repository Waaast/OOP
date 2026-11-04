#ifndef SYNTH_GUITAR_H
#define SYNTH_GUITAR_H

#include "Guitar.h"
#include "IElectronicDevice.h"

class SynthGuitar : public Guitar, public IElectronicDevice
{
private:
    bool powered;
    std::string patch;

public:
    SynthGuitar(
        int stringCount,
        const double* tensions,
        const std::string& patch);

    void powerOn() override;
    void setPatch(const std::string& patch) override;

    void play() override;
    std::string getType() const override;
};

#endif