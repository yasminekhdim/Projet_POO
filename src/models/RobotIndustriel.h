#ifndef ROBOTINDUSTRIEL_H
#define ROBOTINDUSTRIEL_H

#include "Equipement.h"

class RobotIndustriel : public Equipement
{
public:
    // Constructeur
    RobotIndustriel(int id,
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