#include "RobotIndustriel.h"

// Constructeur
RobotIndustriel::RobotIndustriel(int id,
                                 const std::string& nom,
                                 const std::string& emplacement,
                                 EtatEquipement etat)
    : Equipement(id, nom, "Robot Industriel", emplacement, etat)
{
}
// Consulter les informations
std::string RobotIndustriel::consulterInformations() const
{
    return "Robot Industriel ID: " + std::to_string(id) +
           ", Nom: " + nom +
           ", Type: " + type +
           ", Emplacement: " + emplacement;
}

// Demarrer le robot
void RobotIndustriel::demarrer()
{
    etat = EtatEquipement::ACTIF;
}

// Arreter le robot
void RobotIndustriel::arreter()
{
    etat = EtatEquipement::ARRETE;
}

// Modifier les parametres
void RobotIndustriel::modifierParametres(
    const std::string& nouveauNom,
    const std::string& nouvelEmplacement)
{
    Equipement::modifierParametres(nouveauNom, nouvelEmplacement);
}