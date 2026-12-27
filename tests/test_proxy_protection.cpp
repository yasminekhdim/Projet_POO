
#include <iostream>
#include "../src/core/IEquipement.h"
#include "../src/security/ProxyProtection.h"
#include "../src/security/PermissionService.h"

class EquipementTest : public IEquipement
{
public:
    std::string consulterInformations() const override
    {
        return "Machine industrielle : Fonctionnelle";
    }

    void demarrer() override
    {
        std::cout << "Machine demarree !" << std::endl;
    }

    void arreter() override
    {
        std::cout << "Machine arretee !" << std::endl;
    }

    void modifierParametres(
        const std::string &nouveauNom,
        const std::string &nouvelEmplacement) override
    {
        std::cout << "Parametres modifies : "
                  << nouveauNom << " - "
                  << nouvelEmplacement << std::endl;
    }
};

int main()
{
    EquipementTest machine;
    PermissionService permissions;

    std::cout << "===== TEST PROTECTION PROXY ====="
              << std::endl;

    // Test 1 : Operateur
    std::cout << "\n--- Test Operateur ---" << std::endl;

    ProxyProtection proxyOperateur(
        machine,
        Role::Operateur,
        permissions);

    try
    {
        proxyOperateur.demarrer();
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    try
    {
        proxyOperateur.modifierParametres(
            "Machine A",
            "Atelier 1");
    }
    catch (const std::exception &e)
    {
        std::cout << "Operation bloquee : "
                  << e.what() << std::endl;
    }

    // Test 2 : Observateur
    std::cout << "\n--- Test Observateur ---" << std::endl;

    ProxyProtection proxyObservateur(
        machine,
        Role::Observateur,
        permissions);

    try
    {
        proxyObservateur.arreter();
    }
    catch (const std::exception &e)
    {
        std::cout << "Operation bloquee : "
                  << e.what() << std::endl;
    }

    // Test 3 : Administrateur
    std::cout << "\n--- Test Administrateur ---" << std::endl;

    ProxyProtection proxyAdmin(
        machine,
        Role::Administrateur,
        permissions);

    try
    {
        proxyAdmin.modifierParametres(
            "Machine A",
            "Atelier 1");
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    return 0;
}
