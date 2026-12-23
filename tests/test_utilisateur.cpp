#include <iostream>
#include "../src/models/Utilisateur.h"
#include "../src/security/Role.h"

int main()
{
    Utilisateur user(1, "Ben Ali", "Ahmed", "ahmed01", "password123", Role::Technicien);

    std::cout << "ID : " << user.getId() << std::endl;
    std::cout << "Nom : " << user.getNom() << std::endl;
    std::cout << "Prenom : " << user.getPrenom() << std::endl;
    std::cout << "Login : " << user.getLogin() << std::endl;
    std::cout << "Role : "
              << roleToString(user.getRole())
              << std::endl;

    user.setNom("Trabelsi");
    user.setRole(Role::Administrateur);
    std::cout << "\nApres modification : " << user.getNom() << std::endl;
    return 0;
}