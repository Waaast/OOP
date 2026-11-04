#include "Guitar.h"
#include <iostream>

Guitar::Guitar(int stringCount, const double* tensions)
    : StringInstrument(stringCount, tensions)
{
}

std::string Guitar::getType() const
{
    return "Guitar";
}
void Guitar::play()
{
    registerPlay(0);
    std::cout << "Играет гитара\n";
}