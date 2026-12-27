
#include <QCoreApplication>
#include <QDebug>

#include "../src/database/BaseDeDonnees.h"
#include "../src/database/JournalAccesRepository.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    BaseDeDonnees bd;

    if (!bd.ouvrir())
    {
        qDebug() << "Erreur : impossible d'ouvrir la base.";
        return 1;
    }

    JournalAccesRepository journal(bd.getConnexion());

    qDebug() << "===== TEST JOURNAL ACCES =====";

    // Test 1 : acces autorise
    bool test1 = journal.enregistrer(
        1,
        1,
        "demarrer",
        "Autorise");

    // Test 2 : acces refuse
    bool test2 = journal.enregistrer(
        2,
        1,
        "modifierParametres",
        "Refuse");

    if (test1 && test2)
        qDebug() << "Tests d'enregistrement reussis !";
    else
        qDebug() << "Echec d'un test.";

    // Afficher les journaux enregistres
    QList<JournalAcces> journaux = journal.obtenirTous();

    qDebug() << "\n===== JOURNAUX ENREGISTRES =====";

    for (const JournalAcces &entree : journaux)
    {
        qDebug() << "ID :" << entree.getId();
        qDebug() << "Utilisateur :" << entree.getIdUtilisateur();
        qDebug() << "Equipement :" << entree.getIdEquipement();

        qDebug() << "Operation :"
                 << QString::fromStdString(entree.getOperation());

        qDebug() << "Date :"
                 << QString::fromStdString(entree.getDateHeure());

        qDebug() << "Resultat :"
                 << QString::fromStdString(entree.getResultat());

        qDebug() << "-------------------------";
    }
    bd.fermer();

    return 0;
}
