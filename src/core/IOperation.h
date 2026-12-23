
#ifndef IOPERATION_H
#define IOPERATION_H

#include <string>

class IOperation
{
public:
    virtual ~IOperation() = default;

    virtual std::string getNomOperation() const = 0;

    virtual int getIdUtilisateur() const = 0;

    virtual int getIdEquipement() const = 0;

    virtual bool estAutorisee() const = 0;
};

#endif
