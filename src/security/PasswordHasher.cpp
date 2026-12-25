#include "PasswordHasher.h"

#include <openssl/evp.h>
#include <openssl/rand.h>

#include <iomanip>
#include <sstream>
#include <vector>
#include <stdexcept>

namespace
{
    constexpr int ITERATIONS = 600000;
    constexpr int SALT_SIZE = 16;
    constexpr int HASH_SIZE = 32;

    std::string convertirEnHex(const unsigned char *donnees, int taille)
    {
        std::ostringstream resultat;

        for (int i = 0; i < taille; ++i)
        {
            resultat << std::hex
                     << std::setw(2)
                     << std::setfill('0')
                     << static_cast<int>(donnees[i]);
        }

        return resultat.str();
    }

    std::vector<unsigned char> convertirDepuisHex(const std::string &hex)
    {
        if (hex.size() % 2 != 0)
            return {};

        std::vector<unsigned char> resultat;

        for (size_t i = 0; i < hex.size(); i += 2)
        {
            try
            {
                resultat.push_back(
                    static_cast<unsigned char>(
                        std::stoul(hex.substr(i, 2), nullptr, 16)));
            }
            catch (...)
            {
                return {};
            }
        }

        return resultat;
    }
}

std::string PasswordHasher::hasher(const std::string &motDePasse)
{
    unsigned char sel[SALT_SIZE];

    if (RAND_bytes(sel, SALT_SIZE) != 1)
        throw std::runtime_error("Erreur lors de la generation du sel.");

    unsigned char hash[HASH_SIZE];

    if (PKCS5_PBKDF2_HMAC(
            motDePasse.c_str(),
            static_cast<int>(motDePasse.size()),
            sel,
            SALT_SIZE,
            ITERATIONS,
            EVP_sha256(),
            HASH_SIZE,
            hash) != 1)
    {
        throw std::runtime_error("Erreur lors du hachage du mot de passe.");
    }

    return std::to_string(ITERATIONS) + "$" +
           convertirEnHex(sel, SALT_SIZE) + "$" +
           convertirEnHex(hash, HASH_SIZE);
}

bool PasswordHasher::verifier(
    const std::string &motDePasse,
    const std::string &hashStocke)
{
    std::istringstream flux(hashStocke);

    std::string iterationsTexte;
    std::string selTexte;
    std::string hashTexte;

    if (!std::getline(flux, iterationsTexte, '$') ||
        !std::getline(flux, selTexte, '$') ||
        !std::getline(flux, hashTexte, '$'))
    {
        return false;
    }

    int iterations;

    try
    {
        size_t position = 0;
        iterations = std::stoi(iterationsTexte, &position);

        if (position != iterationsTexte.size() ||
            iterations < 100000 ||
            iterations > 2000000)
        {
            return false;
        }
    }
    catch (...)
    {
        return false;
    }

    auto sel = convertirDepuisHex(selTexte);
    auto hashAttendu = convertirDepuisHex(hashTexte);

    if (sel.size() != SALT_SIZE || hashAttendu.size() != HASH_SIZE)
        return false;

    unsigned char nouveauHash[HASH_SIZE];

    if (PKCS5_PBKDF2_HMAC(
            motDePasse.c_str(),
            static_cast<int>(motDePasse.size()),
            sel.data(),
            static_cast<int>(sel.size()),
            iterations,
            EVP_sha256(),
            HASH_SIZE,
            nouveauHash) != 1)
    {
        return false;
    }

    return CRYPTO_memcmp(
               nouveauHash,
               hashAttendu.data(),
               HASH_SIZE) == 0;
}