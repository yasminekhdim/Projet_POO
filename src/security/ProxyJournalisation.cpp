
#include "ProxyJournalisation.h"

#include <stdexcept>

ProxyJournalisation::ProxyJournalisation(
    IEquipement &equipement,
    JournalAccesRepository &journal,
    int idUtilisateur,
    int idEquipement)
    : equipement(equipement),
      journal(journal),
      idUtilisateur(idUtilisateur),
      idEquipement(idEquipement)
{
}

void ProxyJournalisation::enregistrerOperation(
    const std::string &operation,
    const std::string &resultat)
{
    journal.enregistrer(
        idUtilisateur,
        idEquipement,
        operation,
        resultat);
}

std::string ProxyJournalisation::consulterInformations() const
{
    try
    {
        std::string resultat = equipement.consulterInformations();

        const_cast<ProxyJournalisation *>(this)->enregistrerOperation(
            "consulterInformations", "Autorise");

        return resultat;
    }
    catch (...)
    {
        const_cast<ProxyJournalisation *>(this)->enregistrerOperation(
            "consulterInformations", "Refuse");

        throw;
    }
}

void ProxyJournalisation::demarrer()
{
    try
    {
        equipement.demarrer();
        enregistrerOperation("demarrer", "Autorise");
    }
    catch (...)
    {
        enregistrerOperation("demarrer", "Refuse");
        throw;
    }
}

void ProxyJournalisation::arreter()
{
    try
    {
        equipement.arreter();
        enregistrerOperation("arreter", "Autorise");
    }
    catch (...)
    {
        enregistrerOperation("arreter", "Refuse");
        throw;
    }
}

void ProxyJournalisation::modifierParametres(
    const std::string &nouveauNom,
    const std::string &nouvelEmplacement)
{
    try
    {
        equipement.modifierParametres(
            nouveauNom,
            nouvelEmplacement);

        enregistrerOperation("modifierParametres", "Autorise");
    }
    catch (...)
    {
        enregistrerOperation("modifierParametres", "Refuse");
        throw;
    }
}
