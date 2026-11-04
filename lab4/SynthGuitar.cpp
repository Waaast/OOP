#include "SynthGuitar.h"
#include <iostream>
#include <stdexcept>

SynthGuitar::SynthGuitar(
    int stringCount,
    const double* tensions,
    const std::string& patch)
    : Guitar(stringCount, tensions),
      powered(false),
      patch(patch)
{
    if (patch.empty())
    {
        throw std::invalid_argument("Тембр не может быть пустым");
    }
}

void SynthGuitar::powerOn()
{
    powered = true;
}

void SynthGuitar::setPatch(const std::string& patch)
{
    if (patch.empty())
    {
        throw std::invalid_argument("Тембр не может быть пустым");
    }

    this->patch = patch;
}
void SynthGuitar::play()
{
    if (!powered)
    {
        throw std::logic_error("Сначала включите питание");
    }

    registerPlay(3);

    std::cout << "Играет гитара с синтезатором. Тембр: "
              << patch << '\n';
}

std::string SynthGuitar::getType() const
{
    return "SynthGuitar";
}