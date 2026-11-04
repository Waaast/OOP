#ifndef IELECTRONIC_DEVICE_H
#define IELECTRONIC_DEVICE_H

#include <string>

class IElectronicDevice
{
public:
    virtual ~IElectronicDevice() = default;

    virtual void powerOn() = 0;
    virtual void setPatch(const std::string& patch) = 0;
};

#endif