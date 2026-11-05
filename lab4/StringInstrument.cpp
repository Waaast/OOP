#include "StringInstrument.h"
#include <stdexcept>

StringInstrument::StringInstrument(
    int stringCount,
    const double* tensions)
    : stringCount(stringCount), tensions(nullptr)
{
    if (stringCount <= 0 || tensions == nullptr)
    {
        throw std::invalid_argument("Некорректные данные струн");
    }

    for (int i = 0; i < stringCount; i++)
    {
        if (tensions[i] < 0)
        {
            throw std::invalid_argument(
                "Натяжение не может быть отрицательным");
        }
    }

    this->tensions = new double[stringCount];

    for (int i = 0; i < stringCount; i++)
    {
        this->tensions[i] = tensions[i];
    }
}

StringInstrument::StringInstrument(const StringInstrument& other)
    : MusicalInstrument(other),
      stringCount(other.stringCount),
      tensions(new double[other.stringCount])
{
    for (int i = 0; i < stringCount; i++)
    {
        tensions[i] = other.tensions[i];
    }
}

StringInstrument& StringInstrument::operator=(
    const StringInstrument& other)
{
    if (this == &other)
    {
        return *this;
    }

    double* newTensions = new double[other.stringCount];

    for (int i = 0; i < other.stringCount; i++)
    {
        newTensions[i] = other.tensions[i];
    }

    delete[] tensions;

    tensions = newTensions;
    stringCount = other.stringCount;

    return *this;
}

StringInstrument::~StringInstrument()
{
    delete[] tensions;
}

void StringInstrument::tune()
{
    for (int i = 0; i < stringCount; i++)
    {
        tensions[i] = 60.0;
    }
}
double StringInstrument::getTension(int index) const
{
    if (index < 0 || index >= stringCount)
    {
        throw std::out_of_range("Неверный индекс струны");
    }

    return tensions[index];
}