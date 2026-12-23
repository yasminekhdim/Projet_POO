#include <QApplication>
#include <QLabel>
#include <QSqlError>

#include "database/BaseDeDonnees.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    BaseDeDonnees bd;

    QLabel fenetre;

    if (!bd.ouvrir())
    {
        fenetre.setText(
            "Erreur de connexion SQLite : " +
            bd.getConnexion().lastError().text());
    }
    else if (!bd.initialiserSchema())
    {
        fenetre.setText("Erreur lors de l'initialisation du schema !");
    }
    else
    {
        fenetre.setText("SQLite connectee et schema initialise avec succes !");
    }

    fenetre.resize(450, 200);
    fenetre.show();

    return app.exec();
}