
#include "EquipementRepository.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>
#include <QString>
#include <QDateTime>

// Classes derivees
#include "../models/Machine.h"
#include "../models/Convoyeur.h"
#include "../models/RobotIndustriel.h"

// Constructeur
EquipementRepository::EquipementRepository(QSqlDatabase database)
    : db(database)
{
}

// Convertir EtatEquipement en texte SQLite
static QString convertirEtatEnTexte(EtatEquipement etat)
{
    switch (etat)
    {
        case EtatEquipement::ACTIF:
            return "ACTIF";

        case EtatEquipement::ARRETE:
            return "ARRETE";

        case EtatEquipement::MAINTENANCE:
            return "MAINTENANCE";

        case EtatEquipement::DEFAUT:
            return "DEFAUT";
    }

    return "DEFAUT";
}

// Convertir texte SQLite en EtatEquipement
static EtatEquipement convertirTexteEnEtat(const QString& texte)
{
    if (texte == "ACTIF")
        return EtatEquipement::ACTIF;

    if (texte == "ARRETE")
        return EtatEquipement::ARRETE;

    if (texte == "MAINTENANCE")
        return EtatEquipement::MAINTENANCE;

    return EtatEquipement::DEFAUT;
}

// Ajouter un equipement dans SQLite
bool EquipementRepository::ajouter(Equipement& equipement)
{
    QSqlQuery query(db);

    query.prepare(
        "INSERT INTO EQUIPEMENTS "
        "(nom, type, localisation, etat) "
        "VALUES (:nom, :type, :localisation, :etat)"
    );

    query.bindValue(":nom",
        QString::fromStdString(equipement.getNom()));

    query.bindValue(":type",
        QString::fromStdString(equipement.getType()));

    query.bindValue(":localisation",
        QString::fromStdString(equipement.getEmplacement()));

    query.bindValue(":etat",
        convertirEtatEnTexte(equipement.getEtat()));

    if (!query.exec())
    {
        qDebug() << "Erreur lors de l'ajout :"
                 << query.lastError().text();
        return false;
    }

    // Recuperer l'ID genere par SQLite
    int nouvelId = query.lastInsertId().toInt();

    // Mettre a jour l'objet C++
    equipement.setId(nouvelId);

    qDebug() << "Equipement ajoute avec succes !";
    qDebug() << "ID attribue :" << nouvelId;

    // Enregistrer l'evenement AJOUT
    enregistrerEvenement(
        nouvelId,
        "AJOUT",
        "Equipement ajoute : " +
        QString::fromStdString(equipement.getNom())
    );

    return true;
}

// Modifier un equipement dans SQLite
bool EquipementRepository::modifier(const Equipement& equipement)
{
    QSqlQuery query(db);

    query.prepare(
        "UPDATE EQUIPEMENTS SET "
        "nom = :nom, "
        "type = :type, "
        "localisation = :localisation, "
        "etat = :etat "
        "WHERE id_equipement = :id"
    );

    query.bindValue(":nom",
        QString::fromStdString(equipement.getNom()));

    query.bindValue(":type",
        QString::fromStdString(equipement.getType()));

    query.bindValue(":localisation",
        QString::fromStdString(equipement.getEmplacement()));

    query.bindValue(":etat",
        convertirEtatEnTexte(equipement.getEtat()));

    query.bindValue(":id", equipement.getId());

    if (!query.exec())
    {
        qDebug() << "Erreur lors de la modification :"
                 << query.lastError().text();
        return false;
    }

    if (query.numRowsAffected() == 0)
    {
        qDebug() << "Aucun equipement modifie.";
        return false;
    }

    qDebug() << "Equipement modifie avec succes !";

    // Aucun evenement n'est enregistre ici.
    // L'interface choisit le type exact de l'evenement.

    return true;
}

// Supprimer un equipement de SQLite
bool EquipementRepository::supprimer(int id)
{
    QSqlQuery query(db);

    query.prepare(
        "DELETE FROM EQUIPEMENTS "
        "WHERE id_equipement = :id"
    );

    query.bindValue(":id", id);

    if (!query.exec())
    {
        qDebug() << "Erreur lors de la suppression :"
                 << query.lastError().text();
        return false;
    }

    if (query.numRowsAffected() == 0)
    {
        qDebug() << "Aucun equipement trouve avec cet ID.";
        return false;
    }

    qDebug() << "Equipement supprime avec succes !";

    return true;
}

// Recuperer tous les equipements depuis SQLite
QList<Equipement*> EquipementRepository::obtenirTous() const
{
    QList<Equipement*> liste;

    QSqlQuery query(db);

    query.prepare(
        "SELECT id_equipement, nom, type, localisation, etat "
        "FROM EQUIPEMENTS"
    );

    if (!query.exec())
    {
        qDebug() << "Erreur lors de la recuperation :"
                 << query.lastError().text();
        return liste;
    }

    while (query.next())
    {
        int id = query.value("id_equipement").toInt();

        std::string nom =
            query.value("nom").toString().toStdString();

        std::string type =
            query.value("type").toString().toStdString();

        std::string emplacement =
            query.value("localisation").toString().toStdString();

        QString etatTexte =
            query.value("etat").toString();

        EtatEquipement etat =
            convertirTexteEnEtat(etatTexte);

        Equipement* equipement = nullptr;

        if (type == "Machine")
        {
            equipement = new Machine(
                id, nom, emplacement, etat
            );
        }
        else if (type == "Convoyeur")
        {
            equipement = new Convoyeur(
                id, nom, emplacement, etat
            );
        }
        else if (type == "Robot Industriel")
        {
            equipement = new RobotIndustriel(
                id, nom, emplacement, etat
            );
        }

        if (equipement != nullptr)
        {
            liste.append(equipement);
        }
        else
        {
            qDebug() << "Type inconnu :"
                     << QString::fromStdString(type);
        }
    }

    qDebug() << "Nombre d'equipements recuperes :"
             << liste.size();

    return liste;
}

// Enregistrer un evenement dans l'historique SQLite
bool EquipementRepository::enregistrerEvenement(
    int idEquipement,
    const QString& typeEvenement,
    const QString& description)
{
    QSqlQuery query(db);

    query.prepare(
        "INSERT INTO HISTORIQUE_EQUIPEMENT "
        "(id_equipement, type_evenement, description, date_heure) "
        "VALUES (:id, :type, :description, :date)"
    );

    query.bindValue(":id", idEquipement);
    query.bindValue(":type", typeEvenement);
    query.bindValue(":description", description);

    QString dateActuelle =
        QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    query.bindValue(":date", dateActuelle);

    if (!query.exec())
    {
        qDebug() << "Erreur lors de l'enregistrement de l'historique :"
                 << query.lastError().text();

        return false;
    }

    qDebug() << "Evenement enregistre dans l'historique !";

    return true;
}
