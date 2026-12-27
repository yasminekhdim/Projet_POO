
#include "JournalAccesRepository.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDateTime>
#include <QDebug>

JournalAccesRepository::JournalAccesRepository(
    QSqlDatabase database)
    : db(database)
{
}

bool JournalAccesRepository::enregistrer(
    int idUtilisateur,
    int idEquipement,
    const std::string &operation,
    const std::string &resultat)
{
    QSqlQuery query(db);

    query.prepare(
        "INSERT INTO JOURNAL_ACCES "
        "(id_user, id_equipement, operation, date_heure, resultat) "
        "VALUES (:id_user, :id_equipement, :operation, :date_heure, :resultat)");

    QString dateHeure = QDateTime::currentDateTime().toString(Qt::ISODate);

    query.bindValue(":id_user", idUtilisateur);
    query.bindValue(":id_equipement", idEquipement);
    query.bindValue(":operation", QString::fromStdString(operation));
    query.bindValue(":date_heure", dateHeure);
    query.bindValue(":resultat", QString::fromStdString(resultat));

    if (!query.exec())
    {
        qDebug() << "Erreur lors de l'enregistrement du journal :"
                 << query.lastError().text();

        return false;
    }

    qDebug() << "Acces enregistre avec succes !";

    return true;
}

QList<JournalAcces> JournalAccesRepository::obtenirTous() const
{
    QList<JournalAcces> journaux;

    QSqlQuery query(db);

    query.prepare(
        "SELECT id_log, id_user, id_equipement, "
        "operation, date_heure, resultat "
        "FROM JOURNAL_ACCES "
        "ORDER BY id_log DESC");

    if (!query.exec())
    {
        qDebug() << "Erreur lors de la consultation du journal :"
                 << query.lastError().text();

        return journaux;
    }

    while (query.next())
    {
        JournalAcces journal(
            query.value(0).toInt(),
            query.value(1).toInt(),
            query.value(2).toInt(),
            query.value(3).toString().toStdString(),
            query.value(4).toString().toStdString(),
            query.value(5).toString().toStdString());

        journaux.append(journal);
    }

    return journaux;
}
