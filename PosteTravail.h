/**
 * @file PosteTravail.h
 * @brief Declaration de la classe PosteTravail.
 * @author Aya Al Boukri
 */
#ifndef POSTE_TRAVAIL_H
#define POSTE_TRAVAIL_H

#include "Equipement.h"

/**
 * @brief Poste de travail (fixe ou portable).
 * 
 * Maintenance : 5 % du prix, +25 DH si RAM > 32 Go.
 */
class PosteTravail : public Equipement {
public:
    /**
     * @brief Construit un poste de travail.
     * @throw std::invalid_argument si une donnee est invalide.
     */
    PosteTravail(const std::string& numeroSerie, const std::string& marque,
                 const std::string& modele, int annee, double prix,
                 const std::string& os, int ramGo,
                 const std::string& utilisateur = "Non affecte");

    /**
     * @brief Affecte un utilisateur (nom vide : "Non affecte").
     */
    void affecterUtilisateur(const std::string& nom);
    const std::string& getUtilisateur() const;

    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
    void afficherInfos() const override;

private:
    std::string os_;
    int ramGo_;
    std::string utilisateur_;
};

#endif