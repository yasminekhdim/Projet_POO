#include "Machine.h"

// Constructeur
Machine::Machine(int id,
                 const std::string& nom,
                 const std::string& emplacement,
                 EtatEquipement etat)
    : Equipement(id, nom, "Machine", emplacement, etat)
{
}
std::string Machine::consulterInformations() const
{
    return "Machine ID: " + std::to_string(id) +
           ", Nom: " + nom +
           ", Type: " + type +
           ", Emplacement: " + emplacement;
}
void Machine::demarrer()
{
    etat = EtatEquipement::ACTIF;
}
void Machine::arreter()
{
    etat = EtatEquipement::ARRETE;
}
void Machine::modifierParametres(
    const std::string& nouveauNom,
    const std::string& nouvelEmplacement)
{
    Equipement::modifierParametres(nouveauNom, nouvelEmplacement);
}