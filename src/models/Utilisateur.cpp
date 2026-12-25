#include "Utilisateur.h"

Utilisateur::Utilisateur(int id,
                         const std::string &nom,
                         const std::string &prenom,
                         const std::string &login,
                         const std::string &motDePasse,
                         Role role)
    : id(id),
      nom(nom),
      prenom(prenom),
      login(login),
      motDePasse(motDePasse),
      role(role)
{
}

int Utilisateur::getId() const
{
    return id;
}

std::string Utilisateur::getNom() const
{
    return nom;
}

std::string Utilisateur::getPrenom() const
{
    return prenom;
}

std::string Utilisateur::getLogin() const
{
    return login;
}
Role Utilisateur::getRole() const
{
    return role;
}
std::string Utilisateur::getMotDePasse() const
{
    return motDePasse;
}

void Utilisateur::setNom(const std::string &nom)
{
    this->nom = nom;
}

void Utilisateur::setPrenom(const std::string &prenom)
{
    this->prenom = prenom;
}

void Utilisateur::setLogin(const std::string &login)
{
    this->login = login;
}

void Utilisateur::setMotDePasse(const std::string &motDePasse)
{
    this->motDePasse = motDePasse;
}
void Utilisateur::setRole(Role role)
{
    this->role = role;
}
