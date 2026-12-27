
#ifndef FENETREGESTIONEQUIPEMENTS_H
#define FENETREGESTIONEQUIPEMENTS_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>

#include <map>
#include <memory>

#include "../database/EquipementRepository.h"
#include "../database/HistoriqueRepository.h"

#include "../proxy/ProxyCache.h"
#include "../proxy/ProxyHistorique.h"

class FenetreGestionEquipements : public QWidget
{
    Q_OBJECT

private:
    // Repository des equipements
    EquipementRepository &repository;

    // Repository de l'historique
    HistoriqueRepository &historiqueRepository;

    // Tableau des equipements
    QTableWidget *tableau;

    // Boutons
    QPushButton *boutonAjouter;
    QPushButton *boutonModifier;
    QPushButton *boutonSupprimer;
    QPushButton *boutonDemarrer;
    QPushButton *boutonArreter;
    QPushButton *boutonConsulter;
    QPushButton *boutonHistorique;

    // Cache Proxy
    std::map<int, std::unique_ptr<Equipement>> equipementsEnMemoire;
    std::map<int, std::unique_ptr<ProxyCache>> proxiesCache;

    // Virtual Proxy
    std::map<int, std::unique_ptr<ProxyHistorique>> proxiesHistorique;

    // Methodes internes
    void chargerEquipements();
    void viderCache();

private slots:
    void ajouterEquipement();
    void modifierEquipement();
    void supprimerEquipement();
    void demarrerEquipement();
    void arreterEquipement();
    void consulterInformations();
    void consulterHistorique();

public:
    explicit FenetreGestionEquipements(
        EquipementRepository &repo,
        HistoriqueRepository &historiqueRepo,
        QWidget *parent = nullptr
    );
};

#endif
