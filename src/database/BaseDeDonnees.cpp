
#include "BaseDeDonnees.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

BaseDeDonnees::BaseDeDonnees()
{
    connexion = QSqlDatabase::addDatabase("QSQLITE");

    QString chemin = QCoreApplication::applicationDirPath() + "/securegate.db";

    connexion.setDatabaseName(chemin);
}

bool BaseDeDonnees::ouvrir()
{
    if (connexion.isOpen())
        return true;

    return connexion.open();
}

void BaseDeDonnees::fermer()
{
    if (connexion.isOpen())
        connexion.close();
}

bool BaseDeDonnees::estOuverte() const
{
    return connexion.isOpen();
}

QSqlDatabase BaseDeDonnees::getConnexion() const
{
    return connexion;
}
bool BaseDeDonnees::initialiserSchema()
{
    QString chemin = QCoreApplication::applicationDirPath() + "/schema.sql";
    QFile fichier(chemin);

    if (!fichier.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Erreur ouverture schema.sql :" << fichier.errorString();
        return false;
    }

    QString script = fichier.readAll();
    fichier.close();

    QStringList commandes = script.split(';', Qt::SkipEmptyParts);

    QSqlQuery requete(connexion);

    for (const QString &commande : commandes)
    {
        QString sql = commande.trimmed();

        if (sql.isEmpty())
            continue;

        qDebug() << "Execution SQL :" << sql;

        if (!requete.exec(sql))
        {
            qDebug() << "ERREUR SQL :" << requete.lastError().text();
            qDebug() << "Instruction concernee :" << sql;

            return false;
        }
    }

    qDebug() << "Schema SQLite initialise avec succes !";
    return true;
}