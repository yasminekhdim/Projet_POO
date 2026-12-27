
#ifndef JOURNALACCESREPOSITORY_H
#define JOURNALACCESREPOSITORY_H

#include <QSqlDatabase>
#include <string>

#include <QList>
#include "../models/JournalAcces.h"

class JournalAccesRepository
{
private:
    QSqlDatabase db;

public:
    explicit JournalAccesRepository(QSqlDatabase database);
    

    bool enregistrer(
        int idUtilisateur,
        int idEquipement,
        const std::string &operation,
        const std::string &resultat);

    QList<JournalAcces> obtenirTous() const;
};

#endif
