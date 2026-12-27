
cmake_minimum_required(VERSION 3.16)

project(SecureGateMES LANGUAGES CXX)
set(CMAKE_AUTOMOC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Activer Qt
find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)
find_package(OpenSSL REQUIRED)
configure_file(
    ${CMAKE_SOURCE_DIR}/src/database/schema/schema.sql
    ${CMAKE_BINARY_DIR}/schema.sql
    COPYONLY
)

# Application principale
# Application principale
add_executable(SecureGateMES
    src/main.cpp
    src/database/BaseDeDonnees.cpp
    src/database/UtilisateurRepository.cpp
    src/models/Utilisateur.cpp
    src/security/PasswordHasher.cpp
    src/ui/FenetreGestionUtilisateurs.cpp
    src/ui/FenetreGestionUtilisateurs.h
    src/security/PermissionService.cpp
    src/security/ProxyProtection.cpp
    src/database/JournalAccesRepository.cpp
    src/database/JournalAccesRepository.h
    src/security/ProxyJournalisation.cpp
    src/security/ProxyJournalisation.h
    src/models/JournalAcces.cpp
    src/models/JournalAcces.h
    src/ui/FenetreJournalAcces.cpp
    src/ui/FenetreJournalAcces.h
)

target_link_libraries(SecureGateMES PRIVATE
    Qt6::Widgets
    Qt6::Sql
    OpenSSL::Crypto
)

# Test du modèle Utilisateur
add_executable(test_utilisateur
    tests/test_utilisateur.cpp
    src/models/Utilisateur.cpp
    src/security/PasswordHasher.cpp
)

target_link_libraries(test_utilisateur PRIVATE
    OpenSSL::Crypto
)

# Test du Protection Proxy
add_executable(test_proxy_protection
    tests/test_proxy_protection.cpp
    src/security/PermissionService.cpp
    src/security/ProxyProtection.cpp
)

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
