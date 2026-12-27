
#include <QApplication>
#include <QMessageBox>

#include "database/BaseDeDonnees.h"
#include "database/UtilisateurRepository.h"
#include "database/EquipementRepository.h"
#include "database/HistoriqueRepository.h"
#include "database/JournalAccesRepository.h"

#include "ui/FenetreGestionUtilisateurs.h"
#include "ui/FenetreGestionEquipements.h"
#include "ui/FenetreJournalAcces.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 1. Connexion a la base de donnees
    BaseDeDonnees bd;

    if (!bd.ouvrir())
    {
        QMessageBox::critical(
            nullptr,
            "Erreur",
            "Impossible de se connecter a la base de donnees.");

        return 1;
    }

    // 2. Initialiser le schema
    if (!bd.initialiserSchema())
    {
        QMessageBox::critical(
            nullptr,
            "Erreur",
            "Impossible d'initialiser la base de donnees.");

        return 1;
    }

    // 3. Creer les repositories
    UtilisateurRepository repositoryUtilisateurs(
        bd.getConnexion());

    EquipementRepository repositoryEquipements(
        bd.getConnexion());

    HistoriqueRepository repositoryHistorique(
        bd.getConnexion());

    JournalAccesRepository journalRepository(
        bd.getConnexion());

    // 4. Creer les fenetres
    FenetreGestionUtilisateurs fenetreUtilisateurs(
        repositoryUtilisateurs);

    FenetreGestionEquipements fenetreEquipements(
        repositoryEquipements,
        repositoryHistorique);

    FenetreJournalAcces fenetreJournal(
        journalRepository);

    // 5. Afficher les trois fenetres
    fenetreUtilisateurs.show();
    fenetreEquipements.show();
    fenetreJournal.show();

    return app.exec();
}