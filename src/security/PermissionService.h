
#ifndef PERMISSIONSERVICE_H
#define PERMISSIONSERVICE_H

#include "IPermissionService.h"

class PermissionService : public IPermissionService
{
public:
    bool verifierPermission(
        Role role,
        const std::string &operation) const override;
};

#endif
