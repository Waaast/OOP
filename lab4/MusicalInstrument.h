#ifndef MUSICAL_INSTRUMENT_H
#define MUSICAL_INSTRUMENT_H
#include <ostream>
#include <string>

class MusicalInstrument
{
private:
    static int objectCount;
    static int playCounts[4];
protected:
    static void registerPlay(int typeIndex);
public:
    MusicalInstrument();
    MusicalInstrument(const MusicalInstrument& other);
    virtual ~MusicalInstrument();

    virtual void play() = 0;
    virtual void tune() = 0;
    virtual std::string getType() const = 0;

    static int getObjectCount();

    static std::string getMostPlayedType();

    friend void printInfo(const MusicalInstrument& instrument);
};

#endif