#include "Flute.h"
#include <iostream>

Flute::Flute(double diaphragm, const std::string& material)
    : WindInstrument(diaphragm, material)
{
}

std::string Flute::getType() const
{
    return "Flute";
}
void Flute::play()
{
    registerPlay(2);
    std::cout << "Играет флейта\n";
}