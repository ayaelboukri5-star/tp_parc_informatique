/**
 * @file EquipementReseau.h
 * @brief Declaration de la classe EquipementReseau.
 * @author Aya Al Boukri
 */
#ifndef EQUIPEMENT_RESEAU_H
#define EQUIPEMENT_RESEAU_H

#include "Equipement.h"

/**
 * @brief Commutateur, routeur ou borne d'acces.
 * 
 * Maintenance : 7 % du prix, +5 DH par port si debit >= 10 Gbps.
 */
class EquipementReseau : public Equipement {
public:
    /**
     * @brief Construit un equipement reseau.
     * @throw std::invalid_argument si une donnee est invalide.
     */
    EquipementReseau(const std::string& numeroSerie, const std::string& marque,
                     const std::string& modele, int annee, double prix,
                     int nbPorts, double debitGbps, const std::string& adresseIP);

    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
    void afficherInfos() const override;

private:
    int nbPorts_;
    double debitGbps_;
    std::string adresseIP_;
};

#endif