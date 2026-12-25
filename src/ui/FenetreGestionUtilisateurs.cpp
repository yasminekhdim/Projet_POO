
#include "FenetreGestionUtilisateurs.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>

FenetreGestionUtilisateurs::FenetreGestionUtilisateurs(
    UtilisateurRepository &repo,
    QWidget *parent)
    : QWidget(parent), repository(repo)
{
    setWindowTitle("Gestion des utilisateurs - SecureGate MES");
    resize(800, 500);

    tableau = new QTableWidget(this);
    tableau->setColumnCount(5);
    tableau->setHorizontalHeaderLabels({"ID", "Nom", "Prenom", "Login", "Role"});

    tableau->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch);

    tableau->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableau->setSelectionMode(QAbstractItemView::SingleSelection);
    tableau->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QPushButton *boutonAjouter = new QPushButton("Ajouter", this);
    QPushButton *boutonModifier = new QPushButton("Modifier", this);
    QPushButton *boutonSupprimer = new QPushButton("Supprimer", this);
    QPushButton *boutonActualiser = new QPushButton("Actualiser", this);

    QHBoxLayout *boutons = new QHBoxLayout;
    boutons->addWidget(boutonAjouter);
    boutons->addWidget(boutonModifier);
    boutons->addWidget(boutonSupprimer);
    boutons->addWidget(boutonActualiser);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(tableau);
    layout->addLayout(boutons);

    connect(boutonAjouter, &QPushButton::clicked,
            this, &FenetreGestionUtilisateurs::ajouterUtilisateur);

    connect(boutonModifier, &QPushButton::clicked,
            this, &FenetreGestionUtilisateurs::modifierUtilisateur);

    connect(boutonSupprimer, &QPushButton::clicked,
            this, &FenetreGestionUtilisateurs::supprimerUtilisateur);

    connect(boutonActualiser, &QPushButton::clicked,
            this, &FenetreGestionUtilisateurs::chargerUtilisateurs);

    chargerUtilisateurs();
}

void FenetreGestionUtilisateurs::chargerUtilisateurs()
{
    tableau->setRowCount(0);

    QList<Utilisateur> utilisateurs = repository.obtenirTous();

    for (const Utilisateur &user : utilisateurs)
    {
        int ligne = tableau->rowCount();
        tableau->insertRow(ligne);

        tableau->setItem(ligne, 0,
                         new QTableWidgetItem(QString::number(user.getId())));

        tableau->setItem(ligne, 1,
                         new QTableWidgetItem(QString::fromStdString(user.getNom())));

        tableau->setItem(ligne, 2,
                         new QTableWidgetItem(QString::fromStdString(user.getPrenom())));

        tableau->setItem(ligne, 3,
                         new QTableWidgetItem(QString::fromStdString(user.getLogin())));

        tableau->setItem(ligne, 4,
                         new QTableWidgetItem(
                             QString::fromStdString(roleToString(user.getRole()))));
    }
}

void FenetreGestionUtilisateurs::ajouterUtilisateur()
{
    QDialog dialogue(this);
    dialogue.setWindowTitle("Ajouter un utilisateur");

    QFormLayout formulaire(&dialogue);

    QLineEdit nom, prenom, login, motDePasse;
    motDePasse.setEchoMode(QLineEdit::Password);

    QComboBox role;
    role.addItems({"Administrateur", "Technicien",
                   "Operateur", "Observateur"});

    formulaire.addRow("Nom :", &nom);
    formulaire.addRow("Prenom :", &prenom);
    formulaire.addRow("Login :", &login);
    formulaire.addRow("Mot de passe :", &motDePasse);
    formulaire.addRow("Role :", &role);

    QDialogButtonBox boutons(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

    formulaire.addRow(&boutons);

    connect(&boutons, &QDialogButtonBox::accepted,
            &dialogue, &QDialog::accept);

    connect(&boutons, &QDialogButtonBox::rejected,
            &dialogue, &QDialog::reject);

    if (dialogue.exec() != QDialog::Accepted)
        return;

    if (nom.text().isEmpty() || prenom.text().isEmpty() ||
        login.text().isEmpty() || motDePasse.text().isEmpty())
    {
        QMessageBox::warning(this, "Erreur",
                             "Tous les champs sont obligatoires.");
        return;
    }

    Role roles[] = {
        Role::Administrateur, Role::Technicien,
        Role::Operateur, Role::Observateur};

    Utilisateur user(
        0,
        nom.text().toStdString(),
        prenom.text().toStdString(),
        login.text().toStdString(),
        motDePasse.text().toStdString(),
        roles[role.currentIndex()]);

    if (repository.ajouter(user))
    {
        QMessageBox::information(this, "Succès",
                                 "Utilisateur ajouté avec succès.");
        chargerUtilisateurs();
    }
    else
    {
        QMessageBox::warning(this, "Erreur",
                             "Impossible d'ajouter cet utilisateur. "
                             "Vérifiez que le login n'existe pas déjà.");
    }
}

void FenetreGestionUtilisateurs::modifierUtilisateur()
{
    int ligne = tableau->currentRow();

    if (ligne < 0)
    {
        QMessageBox::warning(this, "Attention",
                             "Sélectionnez un utilisateur.");
        return;
    }

    int id = tableau->item(ligne, 0)->text().toInt();

    QList<Utilisateur> utilisateurs = repository.obtenirTous();
    Utilisateur selectionne(0, "", "", "", "", Role::Observateur);

    bool trouve = false;

    for (const Utilisateur &user : utilisateurs)
    {
        if (user.getId() == id)
        {
            selectionne = user;
            trouve = true;
            break;
        }
    }

    if (!trouve)
        return;

    QDialog dialogue(this);
    dialogue.setWindowTitle("Modifier un utilisateur");

    QFormLayout formulaire(&dialogue);

    QLineEdit nom(QString::fromStdString(selectionne.getNom()));
    QLineEdit prenom(QString::fromStdString(selectionne.getPrenom()));
    QLineEdit login(QString::fromStdString(selectionne.getLogin()));
    QLineEdit motDePasse;
    motDePasse.setPlaceholderText("Saisir un nouveau mot de passe");
    motDePasse.setEchoMode(QLineEdit::Password);

    QComboBox role;
    role.addItems({"Administrateur", "Technicien",
                   "Operateur", "Observateur"});
    role.setCurrentIndex(static_cast<int>(selectionne.getRole()));

    formulaire.addRow("Nom :", &nom);
    formulaire.addRow("Prenom :", &prenom);
    formulaire.addRow("Login :", &login);
    formulaire.addRow("Nouveau mot de passe :", &motDePasse);
    formulaire.addRow("Role :", &role);

    QDialogButtonBox boutons(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    formulaire.addRow(&boutons);

    connect(&boutons, &QDialogButtonBox::accepted,
            &dialogue, &QDialog::accept);
    connect(&boutons, &QDialogButtonBox::rejected,
            &dialogue, &QDialog::reject);

    if (dialogue.exec() != QDialog::Accepted)
        return;

    if (nom.text().isEmpty() || prenom.text().isEmpty() ||
        login.text().isEmpty())
    {
        QMessageBox::warning(this, "Erreur",
                             "Le nom, le prénom et le login sont obligatoires.");
        return;
    }

    // Si aucun nouveau mot de passe n'est saisi, conserver l'ancien.
    // Le repository attend un mot de passe en clair pour le hacher.
    // On récupère donc le mot de passe actuel depuis la base :
    // cette récupération sera ajoutée dans le repository si nécessaire.
    if (motDePasse.text().isEmpty())
    {
        QMessageBox::warning(
            this, "Mot de passe requis",
            "Saisissez un nouveau mot de passe pour modifier l'utilisateur.");
        return;
    }

    Role roles[] = {
        Role::Administrateur, Role::Technicien,
        Role::Operateur, Role::Observateur};

    Utilisateur user(
        id,
        nom.text().toStdString(),
        prenom.text().toStdString(),
        login.text().toStdString(),
        motDePasse.text().toStdString(),
        roles[role.currentIndex()]);

    if (repository.modifier(user))
    {
        QMessageBox::information(this, "Succès",
                                 "Utilisateur modifié avec succès.");
        chargerUtilisateurs();
    }
    else
    {
        QMessageBox::warning(this, "Erreur",
                             "Impossible de modifier cet utilisateur.");
    }
}

void FenetreGestionUtilisateurs::supprimerUtilisateur()
{
    int ligne = tableau->currentRow();

    if (ligne < 0)
    {
        QMessageBox::warning(this, "Attention",
                             "Sélectionnez un utilisateur.");
        return;
    }

    int id = tableau->item(ligne, 0)->text().toInt();

    auto reponse = QMessageBox::question(
        this,
        "Confirmation",
        "Voulez-vous vraiment supprimer cet utilisateur ?",
        QMessageBox::Yes | QMessageBox::No);

    if (reponse != QMessageBox::Yes)
        return;

    if (repository.supprimer(id))
    {
        QMessageBox::information(this, "Succès",
                                 "Utilisateur supprimé.");
        chargerUtilisateurs();
    }
    else
    {
        QMessageBox::warning(this, "Erreur",
                             "Impossible de supprimer cet utilisateur.");
    }
}
