
#ifndef BASEDEDONNEES_H
#define BASEDEDONNEES_H

#include <QSqlDatabase>
#include <QString>

class BaseDeDonnees
{
private:
    QSqlDatabase connexion;

public:
    BaseDeDonnees();

    bool ouvrir();
    void fermer();

    bool estOuverte() const;

    QSqlDatabase getConnexion() const;
    bool initialiserSchema();
};

#endif
