#include "Violin.h"
#include <iostream>

Violin::Violin(int stringCount, const double* tensions)
    : StringInstrument(stringCount, tensions)
{
}


void Violin::tune()
{
    StringInstrument::tune();
    std::cout << "Струны скрипки настроены\n";
}

std::string Violin::getType() const
{
    return "Violin";
}
void Violin::play()
{
    registerPlay(1);
    std::cout << "Играет скрипка\n";
}