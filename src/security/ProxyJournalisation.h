
#ifndef PROXYJOURNALISATION_H
#define PROXYJOURNALISATION_H

#include "../core/IEquipement.h"
#include "../database/JournalAccesRepository.h"

class ProxyJournalisation : public IEquipement
{
private:
    IEquipement &equipement;
    JournalAccesRepository &journal;

    int idUtilisateur;
    int idEquipement;

    void enregistrerOperation(
        const std::string &operation,
        const std::string &resultat);

public:
    ProxyJournalisation(
        IEquipement &equipement,
        JournalAccesRepository &journal,
        int idUtilisateur,
        int idEquipement);

    std::string consulterInformations() const override;
    void demarrer() override;
    void arreter() override;
    void modifierParametres(
        const std::string &nouveauNom,
        const std::string &nouvelEmplacement) override;
};

#endif
