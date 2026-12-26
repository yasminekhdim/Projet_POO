#ifndef EQUIPEMENT_H
#define EQUIPEMENT_H

#include <string>
#include "../core/IEquipement.h"

enum class EtatEquipement
{
    ACTIF,
    ARRETE,
    MAINTENANCE,
    DEFAUT
};

class Equipement : public IEquipement
{
protected:
    int id;
    std::string nom;
    std::string type;
    std::string emplacement;
    EtatEquipement etat;

public:
    Equipement(int id,
               const std::string& nom,
               const std::string& type,
               const std::string& emplacement,
               EtatEquipement etat);

    virtual ~Equipement() = default;

    // Getters
    int getId() const;
    std::string getNom() const;
    std::string getType() const;
    std::string getEmplacement() const;
    EtatEquipement getEtat() const;

    // Setters
    void setId(int id);
    void setNom(const std::string& nom);
    void setType(const std::string& type);
    void setEmplacement(const std::string& emplacement);
    void setEtat(EtatEquipement etat);

    // Modifier les parametres
    void modifierParametres(
        const std::string& nouveauNom,
        const std::string& nouvelEmplacement) override;
};

#endif