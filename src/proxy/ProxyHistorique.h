
#ifndef PROXYHISTORIQUE_H
#define PROXYHISTORIQUE_H

#include "../core/IHistorique.h"

#include <vector>
#include <string>

class ProxyHistorique : public IHistorique
{
private:
    IHistorique* historiqueReel;

    int idEquipement;

    mutable std::vector<std::string> historiqueCache;

    mutable bool historiqueCharge;

public:
    ProxyHistorique(
        IHistorique* historique,
        int idEquipement
    );

    ~ProxyHistorique() override = default;

    std::vector<std::string> chargerHistorique(
        int idEquipement
    ) override;
};

#endif
