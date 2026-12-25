#ifndef FENETREGESTIONUTILISATEURS_H
#define FENETREGESTIONUTILISATEURS_H

#include <QWidget>
#include <QTableWidget>

#include "../database/UtilisateurRepository.h"

class FenetreGestionUtilisateurs : public QWidget
{
    Q_OBJECT

private:
    UtilisateurRepository &repository;
    QTableWidget *tableau;

    void chargerUtilisateurs();

private slots:
    void ajouterUtilisateur();
    void modifierUtilisateur();
    void supprimerUtilisateur();

public:
    explicit FenetreGestionUtilisateurs(
        UtilisateurRepository &repo,
        QWidget *parent = nullptr);
};

#endif