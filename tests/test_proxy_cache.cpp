
#include <iostream>
#include <thread>
#include <chrono>

#include "../src/models/Machine.h"
#include "../src/proxy/ProxyCache.h"

int main()
{
    // 1. Creer un equipement reel
    Machine machine(
        1,
        "Machine Test",
        "Atelier A",
        EtatEquipement::ARRETE
    );

    // 2. Creer le ProxyCache
    // Duree de validite : 3 secondes
    ProxyCache proxy(&machine, 3);

    std::cout << "\n--- TEST CACHE MISS ---" << std::endl;

    // Premier acces : le cache est vide
    std::cout << proxy.consulterInformations() << std::endl;

    std::cout << "\n--- TEST CACHE HIT ---" << std::endl;

    // Deuxieme acces : les informations sont dans le cache
    std::cout << proxy.consulterInformations() << std::endl;

    std::cout << "\n--- TEST INVALIDATION ---" << std::endl;

    // Modifier l'equipement
    proxy.modifierParametres(
        "Machine Modifiee",
        "Atelier B"
    );

    // Le cache doit etre invalide
    std::cout << proxy.consulterInformations() << std::endl;

    std::cout << "\n--- TEST TTL ---" << std::endl;

    // Attendre 4 secondes pour depasser le TTL
    std::this_thread::sleep_for(
        std::chrono::seconds(4)
    );

    // Le cache doit etre expire
    std::cout << proxy.consulterInformations() << std::endl;

    std::cout << "\n--- FIN DES TESTS ---" << std::endl;

    return 0;
}