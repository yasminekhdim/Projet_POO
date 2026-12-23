
#ifndef IPERMISSIONSERVICE_H
#define IPERMISSIONSERVICE_H

#include <string>
#include "Role.h"

class IPermissionService
{
public:
    virtual ~IPermissionService() = default;

    virtual bool verifierPermission(
        Role role,
        const std::string &operation) const = 0;
};

#endif
