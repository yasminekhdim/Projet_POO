
-- 1. Roles
CREATE TABLE IF NOT EXISTS ROLES (
    id_role INTEGER PRIMARY KEY AUTOINCREMENT,
    nom_role TEXT NOT NULL UNIQUE
);

-- 2. Utilisateurs
CREATE TABLE IF NOT EXISTS UTILISATEURS (
    id_user INTEGER PRIMARY KEY AUTOINCREMENT,
    nom TEXT NOT NULL,
    prenom TEXT NOT NULL,
    login TEXT NOT NULL UNIQUE,
    password_hash TEXT NOT NULL,
    id_role INTEGER NOT NULL,
    FOREIGN KEY (id_role) REFERENCES ROLES(id_role)
);

-- 3. Equipements
CREATE TABLE IF NOT EXISTS EQUIPEMENTS (
    id_equipement INTEGER PRIMARY KEY AUTOINCREMENT,
    nom TEXT NOT NULL,
    type TEXT NOT NULL,
    localisation TEXT,
    etat TEXT NOT NULL
);

-- 4. Journal des acces
CREATE TABLE IF NOT EXISTS JOURNAL_ACCES (
    id_log INTEGER PRIMARY KEY AUTOINCREMENT,
    id_user INTEGER,
    id_equipement INTEGER,
    operation TEXT NOT NULL,
    date_heure TEXT NOT NULL,
    resultat TEXT NOT NULL,
    FOREIGN KEY (id_user) REFERENCES UTILISATEURS(id_user),
    FOREIGN KEY (id_equipement) REFERENCES EQUIPEMENTS(id_equipement)
);

-- 5. Historique des equipements
CREATE TABLE IF NOT EXISTS HISTORIQUE_EQUIPEMENT (
    id_historique INTEGER PRIMARY KEY AUTOINCREMENT,
    id_equipement INTEGER NOT NULL,
    type_evenement TEXT NOT NULL,
    description TEXT,
    date_heure TEXT NOT NULL,
    FOREIGN KEY (id_equipement) REFERENCES EQUIPEMENTS(id_equipement)
);

-- Insertion des roles initiaux
INSERT OR IGNORE INTO ROLES (nom_role) VALUES
('Administrateur'),
('Technicien'),
('Operateur'),
('Observateur');
