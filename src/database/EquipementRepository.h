
#ifndef EQUIPEMENTREPOSITORY_H
#define EQUIPEMENTREPOSITORY_H

#include <QSqlDatabase>
#include <QList>
#include <QString>

#include "../models/Equipement.h"

class EquipementRepository
{
private:
    QSqlDatabase db;

public:
    // Constructeur
    explicit EquipementRepository(QSqlDatabase database);

    // Ajouter un equipement
    bool ajouter(Equipement& equipement);

    // Modifier un equipement
    bool modifier(const Equipement& equipement);

    // Supprimer un equipement
    bool supprimer(int id);

    // Recuperer tous les equipements
    QList<Equipement*> obtenirTous() const;

    // Enregistrer un evenement dans l'historique
    bool enregistrerEvenement(
        int idEquipement,
        const QString& typeEvenement,
        const QString& description
    );
};

#endif
