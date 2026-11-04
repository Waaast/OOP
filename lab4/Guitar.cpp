#include "Guitar.h"
#include <iostream>

Guitar::Guitar(int stringCount, const double* tensions)
    : StringInstrument(stringCount, tensions)
{
}

void Guitar::play()
{
    std::cout << "Играет гитара\n";
}

std::string Guitar::getType() const
{
    return "Guitar";
}