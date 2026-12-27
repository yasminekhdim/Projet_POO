
#include "GestionEquipements.h"
#include <iostream>

// Ajouter un equipement
void GestionEquipements::ajouterEquipement(Equipement* equipement)
{
    if (equipement != nullptr)
    {
        equipements.push_back(equipement);
    }
}

// Supprimer un equipement par son ID
void GestionEquipements::supprimerEquipement(int id)
{
    for (auto it = equipements.begin(); it != equipements.end(); ++it)
    {
        if ((*it)->getId() == id)
        {
            equipements.erase(it);
            break;
        }
    }
}

// Retourner le nombre d'equipements
int GestionEquipements::nombreEquipements() const
{
    return static_cast<int>(equipements.size());
}
// Afficher tous les equipements
void GestionEquipements::afficherEquipements() const
{
    std::cout << "\n=== LISTE DES EQUIPEMENTS ===" << std::endl;

    for (const Equipement* equipement : equipements)
    {
        std::cout << equipement->consulterInformations()
                  << std::endl;
    }
}