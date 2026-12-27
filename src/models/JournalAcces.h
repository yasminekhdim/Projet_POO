
#ifndef JOURNALACCES_H
#define JOURNALACCES_H

#include <string>

class JournalAcces
{
private:
    int id;
    int idUtilisateur;
    int idEquipement;
    std::string operation;
    std::string dateHeure;
    std::string resultat;

public:
    JournalAcces(
        int id,
        int idUtilisateur,
        int idEquipement,
        const std::string &operation,
        const std::string &dateHeure,
        const std::string &resultat);

    int getId() const;
    int getIdUtilisateur() const;
    int getIdEquipement() const;

    std::string getOperation() const;
    std::string getDateHeure() const;
    std::string getResultat() const;
};

#endif
