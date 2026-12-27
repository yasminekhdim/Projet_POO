
#include "ProxyCache.h"

#include <iostream>

// Constructeur
ProxyCache::ProxyCache(
    IEquipement* equipement,
    int dureeValidite)
    : equipementReel(equipement),
      cacheValide(false),
      dureeValidite(dureeValidite)
{
}

// Verifier si le cache est encore valide
bool ProxyCache::estCacheValide() const
{
    if (!cacheValide)
        return false;

    auto maintenant = std::chrono::steady_clock::now();

    auto dureeEcoulee =
        std::chrono::duration_cast<std::chrono::seconds>(
            maintenant - dateCreation
        ).count();

    return dureeEcoulee < dureeValidite;
}

// Invalider le cache
void ProxyCache::invaliderCache()
{
    cacheValide = false;
    cacheInformations.clear();
}

// Consulter les informations
std::string ProxyCache::consulterInformations() const
{
    if (equipementReel == nullptr)
    {
        return "Erreur : aucun equipement associe.";
    }

    // CACHE HIT
    if (estCacheValide())
    {
        std::cout << "Cache HIT : informations depuis le cache."
                  << std::endl;

        return cacheInformations;
    }

    // CACHE MISS
    std::cout << "Cache MISS : consultation de l'equipement reel."
              << std::endl;

    // Recuperer les informations de l'equipement reel
    cacheInformations =
        equipementReel->consulterInformations();

    // Mettre a jour le cache
    cacheValide = true;

    dateCreation = std::chrono::steady_clock::now();

    return cacheInformations;
}

// Demarrer l'equipement
void ProxyCache::demarrer()
{
    if (equipementReel == nullptr)
        return;

    equipementReel->demarrer();

    // Invalider le cache apres le changement
    invaliderCache();
}

// Arreter l'equipement
void ProxyCache::arreter()
{
    if (equipementReel == nullptr)
        return;

    equipementReel->arreter();

    // Invalider le cache apres le changement
    invaliderCache();
}

// Modifier les parametres
void ProxyCache::modifierParametres(
    const std::string& nouveauNom,
    const std::string& nouvelEmplacement)
{
    if (equipementReel == nullptr)
        return;

    equipementReel->modifierParametres(
        nouveauNom,
        nouvelEmplacement
    );

    // Invalider le cache apres modification
    invaliderCache();
}