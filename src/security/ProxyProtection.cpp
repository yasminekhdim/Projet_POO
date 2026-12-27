
#include "ProxyProtection.h"

#include <stdexcept>

ProxyProtection::ProxyProtection(
    IEquipement &equipement,
    Role role,
    const IPermissionService &service)
    : equipement(equipement),
      roleUtilisateur(role),
      permissionService(service)
{
}

void ProxyProtection::verifierAcces(
    const std::string &operation) const
{
    if (!permissionService.verifierPermission(
            roleUtilisateur, operation))
    {
        throw std::runtime_error(
            "Acces refuse : permissions insuffisantes.");
    }
}

std::string ProxyProtection::consulterInformations() const
{
    verifierAcces("consulterInformations");
    return equipement.consulterInformations();
}

void ProxyProtection::demarrer()
{
    verifierAcces("demarrer");
    equipement.demarrer();
}

void ProxyProtection::arreter()
{
    verifierAcces("arreter");
    equipement.arreter();
}

void ProxyProtection::modifierParametres(
    const std::string &nouveauNom,
    const std::string &nouvelEmplacement)
{
    verifierAcces("modifierParametres");

    equipement.modifierParametres(
        nouveauNom,
        nouvelEmplacement);
}
