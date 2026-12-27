
#ifndef GESTIONEQUIPEMENTS_H
#define GESTIONEQUIPEMENTS_H

#include <vector>
#include "Equipement.h"

class GestionEquipements
{
private:
    std::vector<Equipement*> equipements;

public:
    // Ajouter un equipement
    void ajouterEquipement(Equipement* equipement);

    // Supprimer un equipement par son ID
    void supprimerEquipement(int id);
    int nombreEquipements() const;
    // Afficher tous les equipements
    void afficherEquipements() const;
};

#endif
