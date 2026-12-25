#include <iostream>
#include "../src/models/Utilisateur.h"
#include "../src/security/Role.h"
#include "../src/security/PasswordHasher.h"

int main()
{
    // Test 1 : Classe Utilisateur
    Utilisateur user(
        1, "Ben Ali", "Ahmed",
        "ahmed01", "password123",
        Role::Technicien);

    std::cout << "===== TEST UTILISATEUR =====" << std::endl;

    std::cout << "ID : " << user.getId() << std::endl;
    std::cout << "Nom : " << user.getNom() << std::endl;
    std::cout << "Prenom : " << user.getPrenom() << std::endl;
    std::cout << "Login : " << user.getLogin() << std::endl;
    std::cout << "Role : "
              << roleToString(user.getRole())
              << std::endl;

    user.setNom("Trabelsi");
    user.setRole(Role::Administrateur);

    std::cout << "\nApres modification : "
              << user.getNom() << std::endl;

    // Test 2 : Hachage du mot de passe
    std::cout << "\n===== TEST PASSWORD HASHER =====" << std::endl;

    std::string motDePasse = "password123";

    std::string hash = PasswordHasher::hasher(motDePasse);

    std::cout << "Mot de passe hache : " << hash << std::endl;

    // Vérification du bon mot de passe
    if (PasswordHasher::verifier(motDePasse, hash))
        std::cout << "Mot de passe correct : OK" << std::endl;
    else
        std::cout << "Mot de passe correct : ECHEC" << std::endl;

    // Vérification d'un mauvais mot de passe
    if (!PasswordHasher::verifier("wrongpassword", hash))
        std::cout << "Mot de passe incorrect refuse : OK" << std::endl;
    else
        std::cout << "Mot de passe incorrect refuse : ECHEC" << std::endl;

    return 0;
}