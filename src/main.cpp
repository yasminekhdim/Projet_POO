
#include <QApplication>
#include <QMessageBox>

#include "database/BaseDeDonnees.h"
#include "database/UtilisateurRepository.h"
#include "ui/FenetreGestionUtilisateurs.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    BaseDeDonnees bd;

    if (!bd.ouvrir())
    {
        QMessageBox::critical(
            nullptr,
            "Erreur",
            "Impossible de se connecter à la base de données.");
        return 1;
    }

    UtilisateurRepository repository(bd.getConnexion());

    FenetreGestionUtilisateurs fenetre(repository);
    fenetre.show();

    return app.exec();
}
