
#include "FenetreGestionEquipements.h"

#include "../models/Machine.h"
#include "../models/Convoyeur.h"
#include "../models/RobotIndustriel.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QTableWidgetItem>
#include <QLineEdit>
#include <QStringList>

#include <set>

// Constructeur de la fenetre
FenetreGestionEquipements::FenetreGestionEquipements(
    EquipementRepository &repo,
    HistoriqueRepository &historiqueRepo,
    QWidget *parent)
    : QWidget(parent),
      repository(repo),
      historiqueRepository(historiqueRepo)
{
    setWindowTitle("Gestion des equipements");
    resize(1200, 550);

    // Creer le tableau
    tableau = new QTableWidget(this);

    tableau->setColumnCount(5);

    tableau->setHorizontalHeaderLabels({
        "ID",
        "Nom",
        "Type",
        "Emplacement",
        "Etat"
    });

    tableau->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    tableau->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );

    tableau->setSelectionMode(
        QAbstractItemView::SingleSelection
    );

    tableau->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );

    // Creer les boutons
    boutonAjouter = new QPushButton("Ajouter", this);
    boutonModifier = new QPushButton("Modifier", this);
    boutonSupprimer = new QPushButton("Supprimer", this);
    boutonDemarrer = new QPushButton("Demarrer", this);
    boutonArreter = new QPushButton("Arreter", this);
    boutonConsulter = new QPushButton("Consulter informations", this);
    boutonHistorique = new QPushButton("Consulter historique", this);

    // Disposer les boutons horizontalement
    QHBoxLayout *layoutBoutons = new QHBoxLayout();

    layoutBoutons->addWidget(boutonAjouter);
    layoutBoutons->addWidget(boutonModifier);
    layoutBoutons->addWidget(boutonSupprimer);
    layoutBoutons->addWidget(boutonDemarrer);
    layoutBoutons->addWidget(boutonArreter);
    layoutBoutons->addWidget(boutonConsulter);
    layoutBoutons->addWidget(boutonHistorique);

    // Disposer le tableau et les boutons verticalement
    QVBoxLayout *layoutPrincipal = new QVBoxLayout(this);

    layoutPrincipal->addWidget(tableau);
    layoutPrincipal->addLayout(layoutBoutons);

    setLayout(layoutPrincipal);

    // Connecter les boutons aux fonctions
    connect(boutonAjouter, &QPushButton::clicked,
            this, &FenetreGestionEquipements::ajouterEquipement);

    connect(boutonModifier, &QPushButton::clicked,
            this, &FenetreGestionEquipements::modifierEquipement);

    connect(boutonSupprimer, &QPushButton::clicked,
            this, &FenetreGestionEquipements::supprimerEquipement);

    connect(boutonDemarrer, &QPushButton::clicked,
            this, &FenetreGestionEquipements::demarrerEquipement);

    connect(boutonArreter, &QPushButton::clicked,
            this, &FenetreGestionEquipements::arreterEquipement);

    connect(boutonConsulter, &QPushButton::clicked,
            this, &FenetreGestionEquipements::consulterInformations);

    connect(boutonHistorique, &QPushButton::clicked,
            this, &FenetreGestionEquipements::consulterHistorique);

    // Charger les equipements
    chargerEquipements();
}


// Charger les equipements dans le tableau
void FenetreGestionEquipements::chargerEquipements()
{
    tableau->setRowCount(0);

    QList<Equipement*> liste = repository.obtenirTous();

    std::set<int> idsTrouves;

    for (Equipement* e : liste)
    {
        if (e == nullptr)
            continue;

        int id = e->getId();
        idsTrouves.insert(id);

        if (equipementsEnMemoire.find(id) == equipementsEnMemoire.end())
        {
            equipementsEnMemoire[id] =
                std::unique_ptr<Equipement>(e);

            proxiesCache[id] =
                std::make_unique<ProxyCache>(
                    equipementsEnMemoire[id].get()
                );
        }
        else
        {
            delete e;
        }
    }

    // Supprimer les equipements qui n'existent plus dans SQLite
    for (auto it = equipementsEnMemoire.begin();
         it != equipementsEnMemoire.end();)
    {
        if (idsTrouves.find(it->first) == idsTrouves.end())
        {
            proxiesCache.erase(it->first);
            proxiesHistorique.erase(it->first);

            it = equipementsEnMemoire.erase(it);
        }
        else
        {
            ++it;
        }
    }

    // Afficher les equipements
    for (const auto& paire : equipementsEnMemoire)
    {
        Equipement* e = paire.second.get();

        int ligne = tableau->rowCount();
        tableau->insertRow(ligne);

        tableau->setItem(ligne, 0,
            new QTableWidgetItem(QString::number(e->getId())));

        tableau->setItem(ligne, 1,
            new QTableWidgetItem(QString::fromStdString(e->getNom())));

        tableau->setItem(ligne, 2,
            new QTableWidgetItem(QString::fromStdString(e->getType())));

        tableau->setItem(ligne, 3,
            new QTableWidgetItem(QString::fromStdString(e->getEmplacement())));

        QString etat;

        switch (e->getEtat())
        {
            case EtatEquipement::ACTIF:
                etat = "ACTIF";
                break;

            case EtatEquipement::ARRETE:
                etat = "ARRETE";
                break;

            case EtatEquipement::MAINTENANCE:
                etat = "MAINTENANCE";
                break;

            case EtatEquipement::DEFAUT:
                etat = "DEFAUT";
                break;
        }

        tableau->setItem(ligne, 4,
            new QTableWidgetItem(etat));
    }
}


// Vider le cache
void FenetreGestionEquipements::viderCache()
{
    proxiesCache.clear();
}


// Ajouter un equipement
void FenetreGestionEquipements::ajouterEquipement()
{
    bool ok;

    QStringList types = {
        "Machine",
        "Convoyeur",
        "Robot Industriel"
    };

    QString type = QInputDialog::getItem(
        this,
        "Type",
        "Choisir le type :",
        types,
        0,
        false,
        &ok
    );

    if (!ok)
        return;

    QString nom = QInputDialog::getText(
        this,
        "Nom",
        "Nom de l'equipement :",
        QLineEdit::Normal,
        "",
        &ok
    );

    if (!ok || nom.trimmed().isEmpty())
        return;

    QString emplacement = QInputDialog::getText(
        this,
        "Emplacement",
        "Emplacement de l'equipement :",
        QLineEdit::Normal,
        "",
        &ok
    );

    if (!ok || emplacement.trimmed().isEmpty())
        return;

    Equipement* e = nullptr;

    if (type == "Machine")
    {
        e = new Machine(
            0, nom.toStdString(),
            emplacement.toStdString(),
            EtatEquipement::ARRETE
        );
    }
    else if (type == "Convoyeur")
    {
        e = new Convoyeur(
            0, nom.toStdString(),
            emplacement.toStdString(),
            EtatEquipement::ARRETE
        );
    }
    else if (type == "Robot Industriel")
    {
        e = new RobotIndustriel(
            0, nom.toStdString(),
            emplacement.toStdString(),
            EtatEquipement::ARRETE
        );
    }

    if (e != nullptr)
    {
        bool succes = repository.ajouter(*e);

        if (succes)
        {
            int id = e->getId();

            equipementsEnMemoire[id] =
                std::unique_ptr<Equipement>(e);

            proxiesCache[id] =
                std::make_unique<ProxyCache>(
                    equipementsEnMemoire[id].get()
                );

            QMessageBox::information(
                this,
                "Succes",
                "Equipement ajoute avec succes."
            );

            chargerEquipements();
        }
        else
        {
            delete e;

            QMessageBox::critical(
                this,
                "Erreur",
                "Impossible d'ajouter l'equipement."
            );
        }
    }
}


// Modifier un equipement
void FenetreGestionEquipements::modifierEquipement()
{
    int ligne = tableau->currentRow();

    if (ligne < 0)
    {
        QMessageBox::warning(
            this,
            "Attention",
            "Selectionnez un equipement."
        );
        return;
    }

    int id = tableau->item(ligne, 0)->text().toInt();

    auto it = equipementsEnMemoire.find(id);

    if (it == equipementsEnMemoire.end())
        return;

    Equipement* e = it->second.get();

    bool ok;

    QString nouveauNom = QInputDialog::getText(
        this,
        "Modifier",
        "Nouveau nom :",
        QLineEdit::Normal,
        QString::fromStdString(e->getNom()),
        &ok
    );

    if (!ok || nouveauNom.trimmed().isEmpty())
        return;

    QString nouvelEmplacement = QInputDialog::getText(
        this,
        "Modifier",
        "Nouvel emplacement :",
        QLineEdit::Normal,
        QString::fromStdString(e->getEmplacement()),
        &ok
    );

    if (!ok || nouvelEmplacement.trimmed().isEmpty())
        return;

    // Modifier via ProxyCache
    proxiesCache[id]->modifierParametres(
        nouveauNom.toStdString(),
        nouvelEmplacement.toStdString()
    );

    if (repository.modifier(*e))
    {
        // Enregistrer l'evenement MODIFICATION
        repository.enregistrerEvenement(
            id,
            "MODIFICATION",
            "Informations de l'equipement modifiees"
        );

        QMessageBox::information(
            this,
            "Succes",
            "Equipement modifie."
        );
    }
    else
    {
        QMessageBox::warning(
            this,
            "Erreur",
            "Modification impossible."
        );
    }

    chargerEquipements();
}


// Supprimer un equipement
void FenetreGestionEquipements::supprimerEquipement()
{
    int ligne = tableau->currentRow();

    if (ligne < 0)
    {
        QMessageBox::warning(
            this,
            "Attention",
            "Selectionnez un equipement."
        );
        return;
    }

    int id = tableau->item(ligne, 0)->text().toInt();

    QMessageBox::StandardButton reponse =
        QMessageBox::question(
            this,
            "Confirmation",
            "Voulez-vous vraiment supprimer cet equipement ?"
        );

    if (reponse == QMessageBox::Yes)
    {
        if (repository.supprimer(id))
        {
            proxiesCache.erase(id);
            proxiesHistorique.erase(id);
            equipementsEnMemoire.erase(id);

            QMessageBox::information(
                this,
                "Succes",
                "Equipement supprime."
            );

            chargerEquipements();
        }
        else
        {
            QMessageBox::warning(
                this,
                "Erreur",
                "Suppression impossible."
            );
        }
    }
}


// Demarrer un equipement
void FenetreGestionEquipements::demarrerEquipement()
{
    int ligne = tableau->currentRow();

    if (ligne < 0)
    {
        QMessageBox::warning(
            this,
            "Attention",
            "Selectionnez un equipement."
        );
        return;
    }

    int id = tableau->item(ligne, 0)->text().toInt();

    auto it = equipementsEnMemoire.find(id);

    if (it == equipementsEnMemoire.end())
        return;

    Equipement* e = it->second.get();

    // Demarrer via ProxyCache
    proxiesCache[id]->demarrer();

    // Enregistrer l'etat dans SQLite
    if (repository.modifier(*e))
    {
        // Enregistrer l'evenement DEMARRAGE
        repository.enregistrerEvenement(
            id,
            "DEMARRAGE",
            "Equipement demarre"
        );

        QMessageBox::information(
            this,
            "Succes",
            "Equipement demarre."
        );
    }
    else
    {
        QMessageBox::warning(
            this,
            "Erreur",
            "Impossible de demarrer l'equipement."
        );
    }

    chargerEquipements();
}


// Arreter un equipement
void FenetreGestionEquipements::arreterEquipement()
{
    int ligne = tableau->currentRow();

    if (ligne < 0)
    {
        QMessageBox::warning(
            this,
            "Attention",
            "Selectionnez un equipement."
        );
        return;
    }

    int id = tableau->item(ligne, 0)->text().toInt();

    auto it = equipementsEnMemoire.find(id);

    if (it == equipementsEnMemoire.end())
        return;

    Equipement* e = it->second.get();

    // Arreter via ProxyCache
    proxiesCache[id]->arreter();

    // Enregistrer l'etat dans SQLite
    if (repository.modifier(*e))
    {
        // Enregistrer l'evenement ARRET
        repository.enregistrerEvenement(
            id,
            "ARRET",
            "Equipement arrete"
        );

        QMessageBox::information(
            this,
            "Succes",
            "Equipement arrete."
        );
    }
    else
    {
        QMessageBox::warning(
            this,
            "Erreur",
            "Impossible d'arreter l'equipement."
        );
    }

    chargerEquipements();
}


// Consulter les informations en utilisant ProxyCache
void FenetreGestionEquipements::consulterInformations()
{
    int ligne = tableau->currentRow();

    if (ligne < 0)
    {
        QMessageBox::warning(
            this,
            "Attention",
            "Selectionnez un equipement."
        );
        return;
    }

    int id = tableau->item(ligne, 0)->text().toInt();

    auto it = proxiesCache.find(id);

    if (it == proxiesCache.end())
    {
        QMessageBox::warning(
            this,
            "Erreur",
            "Aucun proxy trouve pour cet equipement."
        );
        return;
    }

    std::string informations =
        it->second->consulterInformations();

    QMessageBox::information(
        this,
        "Informations de l'equipement",
        QString::fromStdString(informations)
    );
}


// Consulter l'historique en utilisant Virtual Proxy
void FenetreGestionEquipements::consulterHistorique()
{
    // Recuperer la ligne selectionnee
    int ligne = tableau->currentRow();

    if (ligne < 0)
    {
        QMessageBox::warning(
            this,
            "Attention",
            "Selectionnez un equipement."
        );
        return;
    }

    // Recuperer l'identifiant de l'equipement
    int id = tableau->item(ligne, 0)->text().toInt();

    // Chercher si un Virtual Proxy existe deja
    auto it = proxiesHistorique.find(id);

    // Si le proxy n'existe pas, le creer
    if (it == proxiesHistorique.end())
    {
        proxiesHistorique[id] =
            std::make_unique<ProxyHistorique>(
                &historiqueRepository,
                id
            );

        it = proxiesHistorique.find(id);
    }

    // Charger l'historique a travers le Virtual Proxy
    std::vector<std::string> historique =
        it->second->chargerHistorique(id);

    // Transformer les evenements en QStringList
    QStringList lignesHistorique;

    for (const std::string& evenement : historique)
    {
        lignesHistorique << QString::fromStdString(evenement);
    }

    // Afficher le resultat
    if (lignesHistorique.isEmpty())
    {
        QMessageBox::information(
            this,
            "Historique",
            "Aucun evenement enregistre pour cet equipement."
        );
    }
    else
    {
        QMessageBox::information(
            this,
            "Historique de l'equipement",
            lignesHistorique.join("\n")
        );
    }
}
