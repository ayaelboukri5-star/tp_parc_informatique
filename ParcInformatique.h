/**
 * @file ParcInformatique.h
 * @brief Declaration du gestionnaire de parc.
 * @author Aya Al Boukri
 */
#ifndef PARC_INFORMATIQUE_H
#define PARC_INFORMATIQUE_H

#include <memory>
#include <string>
#include <vector>

#include "Equipement.h"

/**
 * @brief Gestionnaire du parc : possede les equipements (composition).
 */
class ParcInformatique {
public:
    /**
     * @brief Ajoute un equipement si son numero de serie est unique. O(n).
     * @return false si doublon ou pointeur nul (l'objet est alors detruit).
     */
    bool ajouterEquipement(std::unique_ptr<Equipement> equipement);
    /**
     * @brief Recherche par identifiant. O(n).
     * @return Pointeur non proprietaire, ou nullptr.
     */
    Equipement* rechercherParId(int id) const;
    /**
     * @brief Recherche par numero de serie. O(n).
     * @return Pointeur non proprietaire, ou nullptr.
     */
    Equipement* rechercherParNumeroSerie(const std::string& sn) const;
    /**
     * @brief Supprime un equipement et libere sa memoire. O(n).
     * @return true si supprime, false si introuvable.
     */
    bool supprimerEquipement(int id);
    /**
     * @brief Affiche tous les equipements.
     */
    void afficherInventaire() const;
    /**
     * @brief Affiche les equipements dans un etat donne.
     */
    void afficherParEtat(EtatEquipement etat) const;
    /**
     * @brief Somme des prix d'achat, en DH.
     */
    double calculerCoutTotalAcquisition() const;
    /**
     * @brief Somme des couts annuels de maintenance, en DH.
     */
    double calculerCoutTotalMaintenance() const;

private:
    std::vector<std::unique_ptr<Equipement>> equipements_;
};

#endif