#include "Equipement.h"

// Constructeur
Equipement::Equipement(int id,
                       const std::string& nom,
                       const std::string& type,
                       const std::string& emplacement,
                       EtatEquipement etat)
    : id(id),
      nom(nom),
      type(type),
      emplacement(emplacement),
      etat(etat)
{
}

// Getters

int Equipement::getId() const
{
    return id;
}

std::string Equipement::getNom() const
{
    return nom;
}

std::string Equipement::getType() const
{
    return type;
}

std::string Equipement::getEmplacement() const
{
    return emplacement;
}

EtatEquipement Equipement::getEtat() const
{
    return etat;
}

// Setters

void Equipement::setId(int id)
{
    this->id = id;
}

void Equipement::setNom(const std::string& nom)
{
    this->nom = nom;
}

void Equipement::setType(const std::string& type)
{
    this->type = type;
}

void Equipement::setEmplacement(const std::string& emplacement)
{
    this->emplacement = emplacement;
}

void Equipement::setEtat(EtatEquipement etat)
{
    this->etat = etat;
}

// Modifier les parametres
void Equipement::modifierParametres(
    const std::string& nouveauNom,
    const std::string& nouvelEmplacement)
{
    nom = nouveauNom;
    emplacement = nouvelEmplacement;
}