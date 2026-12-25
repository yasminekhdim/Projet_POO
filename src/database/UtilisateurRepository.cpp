
#include "UtilisateurRepository.h"
#include "../security/PasswordHasher.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

UtilisateurRepository::UtilisateurRepository(QSqlDatabase database)
    : db(database)
{
}

bool UtilisateurRepository::ajouter(const Utilisateur &utilisateur)
{
    QSqlQuery query(db);

    query.prepare(
        "INSERT INTO UTILISATEURS "
        "(nom, prenom, login, password_hash, id_role) "
        "VALUES (:nom, :prenom, :login, :password_hash, :id_role)");

    query.bindValue(":nom", QString::fromStdString(utilisateur.getNom()));
    query.bindValue(":prenom", QString::fromStdString(utilisateur.getPrenom()));
    query.bindValue(":login", QString::fromStdString(utilisateur.getLogin()));

    // Hachage du mot de passe avant son stockage
    std::string hash = PasswordHasher::hasher(
        utilisateur.getMotDePasse());

    query.bindValue(":password_hash", QString::fromStdString(hash));

    query.bindValue(":id_role", static_cast<int>(utilisateur.getRole()) + 1);

    if (!query.exec())
    {
        qDebug() << "Erreur lors de l'ajout :" << query.lastError().text();
        return false;
    }

    qDebug() << "Utilisateur ajoute avec succes !";
    return true;
}

bool UtilisateurRepository::modifier(const Utilisateur &utilisateur)
{
    QSqlQuery query(db);

    query.prepare(
        "UPDATE UTILISATEURS SET "
        "nom = :nom, "
        "prenom = :prenom, "
        "login = :login, "
        "password_hash = :password_hash, "
        "id_role = :id_role "
        "WHERE id_user = :id");

    std::string hash = PasswordHasher::hasher(
        utilisateur.getMotDePasse());

    query.bindValue(":nom", QString::fromStdString(utilisateur.getNom()));
    query.bindValue(":prenom", QString::fromStdString(utilisateur.getPrenom()));
    query.bindValue(":login", QString::fromStdString(utilisateur.getLogin()));
    query.bindValue(":password_hash", QString::fromStdString(hash));
    query.bindValue(":id_role", static_cast<int>(utilisateur.getRole()) + 1);
    query.bindValue(":id", utilisateur.getId());

    if (!query.exec())
    {
        qDebug() << "Erreur lors de la modification :"
                 << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

bool UtilisateurRepository::supprimer(int id)
{
    QSqlQuery query(db);

    query.prepare(
        "DELETE FROM UTILISATEURS WHERE id_user = :id");

    query.bindValue(":id", id);

    if (!query.exec())
    {
        qDebug() << "Erreur lors de la suppression :"
                 << query.lastError().text();
        return false;
    }

    if (query.numRowsAffected() == 0)
    {
        qDebug() << "Aucun utilisateur trouve avec cet ID.";
        return false;
    }

    qDebug() << "Utilisateur supprime avec succes !";
    return true;
}

bool UtilisateurRepository::authentifier(
    const std::string &login,
    const std::string &motDePasse,
    Utilisateur &utilisateurConnecte) const
{
    QSqlQuery query(db);

    query.prepare(
        "SELECT u.id_user, u.nom, u.prenom, u.login, "
        "u.password_hash, r.nom_role "
        "FROM UTILISATEURS u "
        "JOIN ROLES r ON u.id_role = r.id_role "
        "WHERE u.login = :login AND u.password_hash = :password");

    query.bindValue(":login", QString::fromStdString(login));
    query.bindValue(":password", QString::fromStdString(motDePasse));

    if (!query.exec())
    {
        qDebug() << "Erreur lors de l'authentification :"
                 << query.lastError().text();
        return false;
    }

    if (!query.next())
    {
        return false;
    }

    QString nomRole = query.value(5).toString();

    Role role;

    if (nomRole == "Administrateur")
        role = Role::Administrateur;
    else if (nomRole == "Technicien")
        role = Role::Technicien;
    else if (nomRole == "Operateur")
        role = Role::Operateur;
    else
        role = Role::Observateur;

    utilisateurConnecte = Utilisateur(
        query.value(0).toInt(),
        query.value(1).toString().toStdString(),
        query.value(2).toString().toStdString(),
        query.value(3).toString().toStdString(),
        "",
        role);

    return true;
}

QList<Utilisateur> UtilisateurRepository::obtenirTous() const
{
    QList<Utilisateur> utilisateurs;

    QSqlQuery query(db);

    query.prepare(
        "SELECT u.id_user, u.nom, u.prenom, u.login, "
        "u.password_hash, r.nom_role "
        "FROM UTILISATEURS u "
        "JOIN ROLES r ON u.id_role = r.id_role");

    if (!query.exec())
    {
        qDebug() << "Erreur lors de la consultation :"
                 << query.lastError().text();

        return utilisateurs;
    }

    while (query.next())
    {
        QString nomRole = query.value(5).toString();

        Role role;

        if (nomRole == "Administrateur")
            role = Role::Administrateur;
        else if (nomRole == "Technicien")
            role = Role::Technicien;
        else if (nomRole == "Operateur")
            role = Role::Operateur;
        else
            role = Role::Observateur;

        Utilisateur user(
            query.value(0).toInt(),
            query.value(1).toString().toStdString(),
            query.value(2).toString().toStdString(),
            query.value(3).toString().toStdString(),
            query.value(4).toString().toStdString(),
            role);

        utilisateurs.append(user);
    }

    return utilisateurs;
}
