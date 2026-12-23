
#ifndef IHISTORIQUE_H
#define IHISTORIQUE_H

#include <string>
#include <vector>

class IHistorique
{
public:
    virtual ~IHistorique() = default;

    virtual std::vector<std::string> chargerHistorique(int idEquipement) = 0;
};

#endif
