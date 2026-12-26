
#ifndef PROXYCACHE_H
#define PROXYCACHE_H

#include "../core/IEquipement.h"

#include <string>
#include <chrono>

class ProxyCache : public IEquipement
{
private:

    // Pointeur vers l'equipement reel
    IEquipement* equipementReel;

    // Informations stockees dans le cache
    mutable std::string cacheInformations;

    // Indique si le cache est valide
    mutable bool cacheValide;

    // Date de creation du cache
    mutable std::chrono::steady_clock::time_point dateCreation;

    // Duree de validite du cache en secondes
    int dureeValidite;

    // Verifier si le cache est encore valide
    bool estCacheValide() const;

    // Invalider le cache
    void invaliderCache();

public:

    // Constructeur
    explicit ProxyCache(
        IEquipement* equipement,
        int dureeValidite = 30
    );

    // Destructeur
    ~ProxyCache() override = default;

    // Consulter les informations
    std::string consulterInformations() const override;

    // Demarrer l'equipement
    void demarrer() override;

    // Arreter l'equipement
    void arreter() override;

    // Modifier les parametres
    void modifierParametres(
        const std::string& nouveauNom,
        const std::string& nouvelEmplacement
    ) override;
};

#endif
