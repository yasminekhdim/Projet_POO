
#include "ProxyHistorique.h"

#include <iostream>

ProxyHistorique::ProxyHistorique(
    IHistorique* historique,
    int idEquipement
)
    : historiqueReel(historique),
      idEquipement(idEquipement),
      historiqueCharge(false)
{
}

// Charger l'historique uniquement lorsqu'il est demande
std::vector<std::string> ProxyHistorique::chargerHistorique(
    int idEquipement)
{
    // Verifier si le repository reel existe
    if (historiqueReel == nullptr)
    {
        std::cout << "Erreur : aucun repository associe."
                  << std::endl;

        return {};
    }

    // Verifier que l'identifiant correspond a l'equipement
    if (idEquipement != this->idEquipement)
    {
        std::cout << "Erreur : identifiant d'equipement incorrect."
                  << std::endl;

        return {};
    }

    // Si l'historique est deja charge
    if (historiqueCharge)
    {
        std::cout << "Virtual Proxy : historique depuis le cache."
                  << std::endl;

        return historiqueCache;
    }

    // Sinon, charger depuis SQLite
    std::cout << "Virtual Proxy : chargement depuis SQLite."
              << std::endl;

    historiqueCache =
        historiqueReel->chargerHistorique(idEquipement);

    historiqueCharge = true;

    return historiqueCache;
}