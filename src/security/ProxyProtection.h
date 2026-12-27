
#ifndef PROXYPROTECTION_H
#define PROXYPROTECTION_H

#include "../core/IEquipement.h"
#include "IPermissionService.h"
#include "Role.h"

class ProxyProtection : public IEquipement
{
private:
    IEquipement &equipement;
    Role roleUtilisateur;
    const IPermissionService &permissionService;

    void verifierAcces(const std::string &operation) const;

public:
    ProxyProtection(
        IEquipement &equipement,
        Role role,
        const IPermissionService &service);

    std::string consulterInformations() const override;
    void demarrer() override;
    void arreter() override;
    void modifierParametres(
        const std::string &nouveauNom,
        const std::string &nouvelEmplacement) override;
};

#endif
