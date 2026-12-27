
#include "PermissionService.h"

bool PermissionService::verifierPermission(
    Role role,
    const std::string &operation) const
{
    // L'administrateur possède tous les droits.
    if (role == Role::Administrateur)
        return true;

    // Tous les rôles peuvent consulter les informations.
    if (operation == "consulterInformations")
        return true;

    // Le technicien peut effectuer toutes les opérations.
    if (role == Role::Technicien)
        return operation == "demarrer" ||
               operation == "arreter" ||
               operation == "modifierParametres";

    // L'opérateur peut démarrer et arrêter les machines.
    if (role == Role::Operateur)
        return operation == "demarrer" ||
               operation == "arreter";

    // L'observateur ne peut effectuer aucune autre opération.
    return false;
}
