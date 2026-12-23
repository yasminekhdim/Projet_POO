
#ifndef IEQUIPEMENT_H
#define IEQUIPEMENT_H

#include <string>

class IEquipement
{
public:
    virtual ~IEquipement() = default;

    virtual std::string consulterInformations() const = 0;

    virtual void demarrer() = 0;

    virtual void arreter() = 0;

    virtual void modifierParametres() = 0;
};

#endif
