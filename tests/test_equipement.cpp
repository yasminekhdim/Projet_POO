
#include <iostream>

#include "models/Machine.h"
#include "models/Convoyeur.h"
#include "models/RobotIndustriel.h"
#include "models/GestionEquipements.h"

int main()
{
    // Creer les equipements
    Machine machine(1, "Machine CNC", "Atelier A",
                    EtatEquipement::ACTIF);

    Convoyeur convoyeur(2, "Convoyeur A", "Atelier B",
                        EtatEquipement::ARRETE);

    RobotIndustriel robot(3, "Robot ABB", "Atelier C",
                          EtatEquipement::MAINTENANCE);

    // Creer le gestionnaire
    GestionEquipements gestion;

    // Ajouter les equipements
    gestion.ajouterEquipement(&machine);
    gestion.ajouterEquipement(&convoyeur);
    gestion.ajouterEquipement(&robot);
    gestion.afficherEquipements();
    std::cout << "Nombre avant suppression : "
          << gestion.nombreEquipements() << std::endl;

    std::cout << "Les trois equipements ont ete ajoutes."
              << std::endl;

    // Supprimer le convoyeur (ID 2)
    gestion.supprimerEquipement(2);

    std::cout << "Equipement ID 2 supprime."
              << std::endl;

    std::cout << "Nombre apres suppression : "
          << gestion.nombreEquipements() << std::endl;
    gestion.afficherEquipements();
}
