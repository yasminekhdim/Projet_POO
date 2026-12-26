#include "Convoyeur.h"

// Constructeur
Convoyeur::Convoyeur(int id,
                     const std::string& nom,
                     const std::string& emplacement,
                     EtatEquipement etat)
    : Equipement(id, nom, "Convoyeur", emplacement, etat)
{
}
// Consulter les informations
std::string Convoyeur::consulterInformations() const
{
    return "Convoyeur ID: " + std::to_string(id) +
           ", Nom: " + nom +
           ", Type: " + type +
           ", Emplacement: " + emplacement;
}

// Demarrer le convoyeur
void Convoyeur::demarrer()
{
    etat = EtatEquipement::ACTIF;
}

// Arreter le convoyeur
void Convoyeur::arreter()
{
    etat = EtatEquipement::ARRETE;
}

// Modifier les parametres
void Convoyeur::modifierParametres(
    const std::string& nouveauNom,
    const std::string& nouvelEmplacement)
{
    Equipement::modifierParametres(nouveauNom, nouvelEmplacement);
}