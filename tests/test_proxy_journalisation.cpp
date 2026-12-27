
#include <QCoreApplication>
#include <QSqlQuery>
#include <QDebug>

#include "../src/core/IEquipement.h"
#include "../src/database/BaseDeDonnees.h"
#include "../src/database/JournalAccesRepository.h"
#include "../src/security/PermissionService.h"
#include "../src/security/ProxyProtection.h"
#include "../src/security/ProxyJournalisation.h"

#include <stdexcept>

class EquipementTest : public IEquipement
{
public:
    std::string consulterInformations() const override
    {
        return "Machine fonctionnelle";
    }

    void demarrer() override
    {
        qDebug() << "Machine demarree !";
    }

    void arreter() override
    {
        qDebug() << "Machine arretee !";
    }

    void modifierParametres(
        const std::string &nouveauNom,
        const std::string &nouvelEmplacement) override
    {
        qDebug() << "Parametres modifies :"
                 << QString::fromStdString(nouveauNom)
                 << "-"
                 << QString::fromStdString(nouvelEmplacement);
    }
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    BaseDeDonnees bd;

    if (!bd.ouvrir())
    {
        qDebug() << "Erreur ouverture base de donnees.";
        return 1;
    }

    JournalAccesRepository journal(bd.getConnexion());
    PermissionService permissions;
    EquipementTest machine;

    ProxyProtection proxyProtection(
        machine,
        Role::Operateur,
        permissions);

    ProxyJournalisation proxyJournal(
        proxyProtection,
        journal,
        1,
        1);

    qDebug() << "===== TEST PROXY JOURNALISATION =====";

    // Test 1 : operation autorisee
    try
    {
        proxyJournal.demarrer();
    }
    catch (const std::exception &e)
    {
        qDebug() << e.what();
    }

    // Test 2 : operation refusee
    try
    {
        proxyJournal.modifierParametres(
            "Machine A",
            "Atelier 1");
    }
    catch (const std::exception &e)
    {
        qDebug() << "Acces bloque :" << e.what();
    }

    // Verification du journal
    QSqlQuery query(bd.getConnexion());

    query.exec(
        "SELECT operation, resultat "
        "FROM JOURNAL_ACCES "
        "ORDER BY id_log DESC LIMIT 2");

    qDebug() << "\n===== RESULTATS DU JOURNAL =====";

    while (query.next())
    {
        qDebug() << query.value(0).toString()
                 << "->"
                 << query.value(1).toString();
    }

    bd.fermer();

    return 0;
}
