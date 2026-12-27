
cmake_minimum_required(VERSION 3.16)

project(SecureGateMES LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_AUTOMOC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Activer Qt et OpenSSL
find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)
find_package(OpenSSL REQUIRED)

configure_file(
    ${CMAKE_SOURCE_DIR}/src/database/schema/schema.sql
    ${CMAKE_BINARY_DIR}/schema.sql
    COPYONLY
)

# ==========================================
# APPLICATION PRINCIPALE
# ==========================================

add_executable(SecureGateMES
    src/main.cpp

    # Gestion des utilisateurs - M1
    src/database/BaseDeDonnees.cpp
    src/database/UtilisateurRepository.cpp
    src/models/Utilisateur.cpp
    src/security/PasswordHasher.cpp
    src/ui/FenetreGestionUtilisateurs.cpp
    src/ui/FenetreGestionUtilisateurs.h

    # Protection Proxy - M2
    src/security/PermissionService.cpp
    src/security/ProxyProtection.cpp

    # Journalisation - M3
    src/database/JournalAccesRepository.cpp
    src/database/JournalAccesRepository.h
    src/security/ProxyJournalisation.cpp
    src/security/ProxyJournalisation.h
    src/models/JournalAcces.cpp
    src/models/JournalAcces.h
    src/ui/FenetreJournalAcces.cpp
    src/ui/FenetreJournalAcces.h

    # Gestion des équipements - M4
    src/models/Equipement.cpp
    src/models/Equipement.h
    src/models/Machine.h
    src/models/Machine.cpp
    src/models/Convoyeur.h
    src/models/Convoyeur.cpp
    src/models/RobotIndustriel.h
    src/models/RobotIndustriel.cpp
    src/database/EquipementRepository.h
    src/database/EquipementRepository.cpp
    src/ui/FenetreGestionEquipements.cpp
    src/ui/FenetreGestionEquipements.h

    # Cache Proxy - M5
    src/proxy/ProxyCache.h
    src/proxy/ProxyCache.cpp

    # Virtual Proxy - M6
    src/database/HistoriqueRepository.h
    src/database/HistoriqueRepository.cpp
    src/proxy/ProxyHistorique.h
    src/proxy/ProxyHistorique.cpp
)

target_link_libraries(SecureGateMES PRIVATE
    Qt6::Widgets
    Qt6::Sql
    OpenSSL::Crypto
)

# ==========================================
# TESTS
# ==========================================

# Test du modèle Utilisateur - M1
add_executable(test_utilisateur
    tests/test_utilisateur.cpp
    src/models/Utilisateur.cpp
    src/security/PasswordHasher.cpp
)

target_link_libraries(test_utilisateur PRIVATE
    OpenSSL::Crypto
)

# Test du Protection Proxy - M2
add_executable(test_proxy_protection
    tests/test_proxy_protection.cpp
    src/security/PermissionService.cpp
    src/security/ProxyProtection.cpp
)

# Test du Journal des accès - M3
add_executable(test_journal_acces
    tests/test_journal_acces.cpp
    src/database/BaseDeDonnees.cpp
    src/database/JournalAccesRepository.cpp
    src/models/JournalAcces.cpp
)

target_link_libraries(test_journal_acces PRIVATE
    Qt6::Core
    Qt6::Sql
)

# Test du Proxy Journalisation - M3
add_executable(test_proxy_journalisation
    tests/test_proxy_journalisation.cpp
    src/database/BaseDeDonnees.cpp
    src/database/JournalAccesRepository.cpp
    src/models/JournalAcces.cpp
    src/security/PermissionService.cpp
    src/security/ProxyProtection.cpp
    src/security/ProxyJournalisation.cpp
)

target_link_libraries(test_proxy_journalisation PRIVATE
    Qt6::Core
    Qt6::Sql
)

# Test du module Equipement - M4
add_executable(test_equipement
    tests/test_equipement.cpp
    src/models/Equipement.cpp
    src/models/Machine.cpp
    src/models/Convoyeur.cpp
    src/models/RobotIndustriel.cpp
    src/models/GestionEquipements.h
    src/models/GestionEquipements.cpp
)

target_include_directories(test_equipement PRIVATE
    src
)

# Test du repository Equipement - M4
add_executable(test_equipement_repository
    tests/test_equipement_repository.cpp
    src/database/BaseDeDonnees.cpp
    src/database/EquipementRepository.cpp
    src/models/Equipement.cpp
    src/models/Machine.cpp
    src/models/Convoyeur.cpp
    src/models/RobotIndustriel.cpp
)

target_include_directories(test_equipement_repository PRIVATE
    src
)

target_link_libraries(test_equipement_repository PRIVATE
    Qt6::Core
    Qt6::Sql
)

# Test du Cache Proxy - M5
add_executable(test_proxy_cache
    tests/test_proxy_cache.cpp
    src/proxy/ProxyCache.cpp
    src/models/Equipement.cpp
    src/models/Machine.cpp
)

target_include_directories(test_proxy_cache PRIVATE
    src
)
