
cmake_minimum_required(VERSION 3.16)

project(SecureGateMES LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Activer Qt
find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)
configure_file(
    ${CMAKE_SOURCE_DIR}/src/database/schema/schema.sql
    ${CMAKE_BINARY_DIR}/schema.sql
    COPYONLY
)

# Application principale
add_executable(SecureGateMES
    src/main.cpp
    src/database/BaseDeDonnees.cpp
)

target_link_libraries(SecureGateMES PRIVATE
    Qt6::Widgets
    Qt6::Sql
)

# Test du modèle Utilisateur
add_executable(test_utilisateur
    tests/test_utilisateur.cpp
    src/models/Utilisateur.cpp
)
