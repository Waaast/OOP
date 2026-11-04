#include "Violin.h"
#include <iostream>

Violin::Violin(int stringCount, const double* tensions)
    : StringInstrument(stringCount, tensions)
{
}

void Violin::play()
{
    std::cout << "Играет скрипка\n";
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