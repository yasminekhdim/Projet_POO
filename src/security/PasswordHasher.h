#ifndef PASSWORDHASHER_H
#define PASSWORDHASHER_H

#include <string>

class PasswordHasher
{
public:
    static std::string hasher(const std::string &motDePasse);

    static bool verifier(
        const std::string &motDePasse,
        const std::string &hash);
};

#endif