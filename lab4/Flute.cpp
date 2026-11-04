#include "Flute.h"
#include <iostream>

Flute::Flute(double diaphragm, const std::string& material)
    : WindInstrument(diaphragm, material)
{
}

void Flute::play()
{
    std::cout << "Играет флейта\n";
}

std::string Flute::getType() const
{
    return "Flute";
}