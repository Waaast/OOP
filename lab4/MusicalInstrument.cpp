#include "MusicalInstrument.h"
#include <iostream>

int MusicalInstrument::objectCount = 0;

int MusicalInstrument::getObjectCount()
{
    return objectCount;
}

MusicalInstrument::MusicalInstrument()
{
    objectCount++;
}

MusicalInstrument::MusicalInstrument(const MusicalInstrument&)
{
    objectCount++;
}

MusicalInstrument::~MusicalInstrument()
{
    objectCount--;
}

int MusicalInstrument::playCounts[4] = {};

void MusicalInstrument::registerPlay(int typeIndex)
{
    playCounts[typeIndex]++;
}

std::string MusicalInstrument::getMostPlayedType()
{
    int mostPlayedIndex = 0;

    for (int i = 1; i < 4; i++)
    {
        if (playCounts[i] > playCounts[mostPlayedIndex])
        {
            mostPlayedIndex = i;
        }
    }

    if (playCounts[mostPlayedIndex] == 0)
    {
        return "None";
    }

    const std::string types[4]{
        "Guitar",
        "Violin",
        "Flute",
        "SynthGuitar"
    };

    return types[mostPlayedIndex];
}
void printInfo(const MusicalInstrument& instrument)
{
    std::cout << "Тип: " << instrument.getType() << "\nВсего инструментов: " << MusicalInstrument::objectCount << '\n';
}