
#include <QCoreApplication>
#include <QDebug>
#include <QList>

#include "../src/database/BaseDeDonnees.h"
#include "../src/database/EquipementRepository.h"

#include "../src/models/Machine.h"
#include "../src/models/Convoyeur.h"
#include "../src/models/RobotIndustriel.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    // 1. Ouvrir la base de donnees
    BaseDeDonnees bd;

    if (!bd.ouvrir())
    {
        qDebug() << "ERREUR : connexion SQLite impossible.";
        return 1;
    }

    // 2. Initialiser les tables
    if (!bd.initialiserSchema())
    {
        qDebug() << "ERREUR : initialisation du schema impossible.";
        return 1;
    }

    // 3. Creer le repository
    EquipementRepository repository(bd.getConnexion());

    // 4. Creer une machine de test
    Machine machine(
        0,
        "Machine Test",
        "Atelier A",
        EtatEquipement::ARRETE
    );

    // 5. Ajouter la machine
    qDebug() << "\n--- TEST AJOUT ---";

    if (!repository.ajouter(machine))
    {
        qDebug() << "ECHEC : ajout impossible.";
        return 1;
    }

    qDebug() << "SUCCES : machine ajoutee.";
    qDebug() << "ID SQLite :" << machine.getId();

    // 6. Recuperer tous les equipements
    qDebug() << "\n--- TEST RECUPERATION ---";

    QList<Equipement*> liste = repository.obtenirTous();

    bool machineTrouvee = false;

    for (Equipement* e : liste)
    {
        if (e != nullptr)
        {
            qDebug() << QString::fromStdString(
                e->consulterInformations()
            );

            if (e->getId() == machine.getId())
            {
                machineTrouvee = true;
            }
        }
    }

    if (machineTrouvee)
        qDebug() << "SUCCES : machine retrouvee.";
    else
        qDebug() << "ECHEC : machine non retrouvee.";

    // Liberer la memoire
    for (Equipement* e : liste)
    {
        delete e;
    }

    // 7. Modifier la machine
    qDebug() << "\n--- TEST MODIFICATION ---";

    machine.modifierParametres(
        "Machine Modifiee",
        "Atelier B"
    );

    if (repository.modifier(machine))
        qDebug() << "SUCCES : machine modifiee.";
    else
        qDebug() << "ECHEC : modification impossible.";

    // 8. Supprimer la machine
    qDebug() << "\n--- TEST SUPPRESSION ---";

    if (repository.supprimer(machine.getId()))
        qDebug() << "SUCCES : machine supprimee.";
    else
        qDebug() << "ECHEC : suppression impossible.";

    // 9. Fermer la connexion
    bd.fermer();

    qDebug() << "\n--- FIN DES TESTS ---";

    return 0;
}
