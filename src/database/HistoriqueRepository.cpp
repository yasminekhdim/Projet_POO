
#include "HistoriqueRepository.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

HistoriqueRepository::HistoriqueRepository(QSqlDatabase database)
    : db(database)
{
}

// Recuperer l'historique d'un equipement depuis SQLite
std::vector<std::string> HistoriqueRepository::chargerHistorique(
    int idEquipement)
{
    std::vector<std::string> historique;

    QSqlQuery query(db);

    query.prepare(
        "SELECT type_evenement, description, date_heure "
        "FROM HISTORIQUE_EQUIPEMENT "
        "WHERE id_equipement = :id "
        "ORDER BY date_heure DESC"
    );

    query.bindValue(":id", idEquipement);

    if (!query.exec())
    {
        qDebug() << "Erreur lors du chargement de l'historique :"
                 << query.lastError().text();

        return historique;
    }

    while (query.next())
    {
        QString typeEvenement =
            query.value("type_evenement").toString();

        QString description =
            query.value("description").toString();

        QString dateHeure =
            query.value("date_heure").toString();

        QString evenement =
            dateHeure + " | " +
            typeEvenement + " | " +
            description;

        historique.push_back(evenement.toStdString());
    }

    qDebug() << "Nombre d'evenements recuperes :"
             << historique.size();

    return historique;
}
