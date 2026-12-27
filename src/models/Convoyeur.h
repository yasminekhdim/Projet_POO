#ifndef CONVOYEUR_H
#define CONVOYEUR_H

#include "Equipement.h"

class Convoyeur : public Equipement
{
public:
    // Constructeur
    Convoyeur(int id,
              const std::string& nom,
              const std::string& emplacement,
              EtatEquipement etat);

    // Méthodes héritées
    std::string consulterInformations() const override;
    void demarrer() override;
    void arreter() override;
    void modifierParametres(
    const std::string& nouveauNom,
    const std::string& nouvelEmplacement
) override;
};

#endif