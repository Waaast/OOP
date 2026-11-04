#include "WindInstrument.h"

WindInstrument::WindInstrument(
    double diaphragm,
    const std::string& material)
    : diaphragm(diaphragm), material(material)
{
}

void WindInstrument::tune()
{
    diaphragm = 1.0;
}