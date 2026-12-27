
#include "JournalAcces.h"

JournalAcces::JournalAcces(
    int id,
    int idUtilisateur,
    int idEquipement,
    const std::string &operation,
    const std::string &dateHeure,
    const std::string &resultat)
    : id(id),
      idUtilisateur(idUtilisateur),
      idEquipement(idEquipement),
      operation(operation),
      dateHeure(dateHeure),
      resultat(resultat)
{
}

int JournalAcces::getId() const
{
    return id;
}

int JournalAcces::getIdUtilisateur() const
{
    return idUtilisateur;
}

int JournalAcces::getIdEquipement() const
{
    return idEquipement;
}

std::string JournalAcces::getOperation() const
{
    return operation;
}

std::string JournalAcces::getDateHeure() const
{
    return dateHeure;
}

std::string JournalAcces::getResultat() const
{
    return resultat;
}
