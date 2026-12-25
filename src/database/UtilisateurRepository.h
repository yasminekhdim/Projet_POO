
#ifndef UTILISATEURREPOSITORY_H
#define UTILISATEURREPOSITORY_H

#include <QSqlDatabase>
#include <QList>
#include <string>

#include "../models/Utilisateur.h"

class UtilisateurRepository
{
private:
    QSqlDatabase db;

public:
    explicit UtilisateurRepository(QSqlDatabase database);

    bool ajouter(const Utilisateur &utilisateur);
    bool modifier(const Utilisateur &utilisateur);
    bool supprimer(int id);
    bool authentifier(
        const std::string &login,
        const std::string &motDePasse,
        Utilisateur &utilisateurConnecte) const;
    QList<Utilisateur> obtenirTous() const;
};

#endif
