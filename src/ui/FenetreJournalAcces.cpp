
#include "FenetreJournalAcces.h"

#include "../database/JournalAccesRepository.h"

#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QString>

FenetreJournalAcces::FenetreJournalAcces(
    JournalAccesRepository &repository,
    QWidget *parent)
    : QWidget(parent),
      repository(repository)
{
    setWindowTitle("SecureGate MES - Journal des acces");
    resize(950, 550);

    QVBoxLayout *layout = new QVBoxLayout(this);

    QLabel *titre = new QLabel("Historique des acces");
    titre->setStyleSheet(
        "font-size: 22px;"
        "font-weight: bold;"
        "color: #00704b;"
        "padding: 10px;");

    tableau = new QTableWidget(this);

    tableau->setColumnCount(6);
    tableau->setHorizontalHeaderLabels({"ID",
                                        "Utilisateur",
                                        "Equipement",
                                        "Operation",
                                        "Date et heure",
                                        "Resultat"});

    tableau->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch);

    tableau->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableau->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableau->setAlternatingRowColors(true);

    QPushButton *boutonActualiser =
        new QPushButton("Actualiser");

    connect(
        boutonActualiser,
        &QPushButton::clicked,
        this,
        &FenetreJournalAcces::chargerJournaux);

    layout->addWidget(titre);
    layout->addWidget(tableau);
    layout->addWidget(boutonActualiser);

    chargerJournaux();
}

void FenetreJournalAcces::chargerJournaux()
{
    tableau->setRowCount(0);

    QList<JournalAcces> journaux = repository.obtenirTous();

    for (const JournalAcces &entree : journaux)
    {
        int ligne = tableau->rowCount();
        tableau->insertRow(ligne);

        tableau->setItem(
            ligne, 0,
            new QTableWidgetItem(QString::number(entree.getId())));

        tableau->setItem(
            ligne, 1,
            new QTableWidgetItem(QString::number(entree.getIdUtilisateur())));

        tableau->setItem(
            ligne, 2,
            new QTableWidgetItem(QString::number(entree.getIdEquipement())));

        tableau->setItem(
            ligne, 3,
            new QTableWidgetItem(
                QString::fromStdString(entree.getOperation())));

        tableau->setItem(
            ligne, 4,
            new QTableWidgetItem(
                QString::fromStdString(entree.getDateHeure())));

        QTableWidgetItem *resultat =
            new QTableWidgetItem(
                QString::fromStdString(entree.getResultat()));

        tableau->setItem(ligne, 5, resultat);
    }
}
