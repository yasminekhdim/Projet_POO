#ifndef ROLE_H
#define ROLE_H

enum class Role
{
    Administrateur,
    Technicien,
    Operateur,
    Observateur
};

#include <string>

inline std::string roleToString(Role role)
{
    switch (role)
    {
        case Role::Administrateur:
            return "Administrateur";

        case Role::Technicien:
            return "Technicien";

        case Role::Operateur:
            return "Operateur";

        case Role::Observateur:
            return "Observateur";

        default:
            return "Inconnu";
    }
}
#endif