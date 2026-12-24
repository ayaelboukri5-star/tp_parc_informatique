/**
 * @file ParcInformatique.cpp
 * @brief Implementation du gestionnaire de parc.
 * @author Aya Al Boukri
 */
#include "ParcInformatique.h"

#include <algorithm>
#include <iostream>
#include <utility>

bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> equipement) {
    if (!equipement || rechercherParNumeroSerie(equipement->getNumeroSerie()))
        return false; // l'objet refuse est detruit automatiquement
    equipements_.push_back(std::move(equipement));
    return true;
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& e : equipements_)
        if (e->getId() == id) return e.get();
    return nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& sn) const {
    for (const auto& e : equipements_)
        if (e->getNumeroSerie() == sn) return e.get();
    return nullptr;
}

bool ParcInformatique::supprimerEquipement(int id) {
    auto it = std::find_if(equipements_.begin(), equipements_.end(),
        [id](const std::unique_ptr<Equipement>& e) { return e->getId() == id; });
    if (it == equipements_.end()) return false;
    equipements_.erase(it); // unique_ptr libere la memoire
    return true;
}

void ParcInformatique::afficherInventaire() const {
    std::cout << "\n=== INVENTAIRE COMPLET DU PARC INFORMATIQUE ===\n";
    for (const auto& e : equipements_) {
        e->afficherInfos();
        std::cout << std::string(70, '-') << '\n';
    }
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    std::cout << "\n=== EQUIPEMENTS : " << etatToString(etat) << " ===\n";
    for (const auto& e : equipements_) {
        if (e->getEtat() == etat) {
            e->afficherInfos();
            std::cout << std::string(70, '-') << '\n';
        }
    }
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0.0;
    for (const auto& e : equipements_) total += e->getPrixAchat();
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0.0;
    for (const auto& e : equipements_) total += e->calculerCoutMaintenance();
    return total;
}