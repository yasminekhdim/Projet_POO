
#ifndef MACHINE_H
#define MACHINE_H

#include "Equipement.h"

class Machine : public Equipement
{
public:
    // Constructeur
    Machine(int id,
            const std::string& nom,
            const std::string& emplacement,
            EtatEquipement etat);

    // Méthodes héritées de IEquipement
    std::string consulterInformations() const override;
    void demarrer() override;
    void arreter() override;
    void modifierParametres(
    const std::string& nouveauNom,
    const std::string& nouvelEmplacement
) override;
};

#endif
