#ifndef UTILISATEUR_H
#define UTILISATEUR_H

#include <string>
#include "../security/Role.h"

class Utilisateur
{
private:
    int id;
    std::string nom;
    std::string prenom;
    std::string login;
    std::string motDePasse;
    Role role;

public:
    Utilisateur(int id,
                const std::string &nom,
                const std::string &prenom,
                const std::string &login,
                const std::string &motDePasse,
                Role role);

    int getId() const;
    std::string getNom() const;
    std::string getPrenom() const;
    std::string getLogin() const;
    Role getRole() const;
    std::string getMotDePasse() const;
    void setRole(Role role);
    void setNom(const std::string &nom);
    void setPrenom(const std::string &prenom);
    void setLogin(const std::string &login);
    void setMotDePasse(const std::string &motDePasse);
};

#endif