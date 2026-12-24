/**
 * @file PosteTravail.cpp
 * @brief Implementation de la classe PosteTravail.
 * @author Aya Al Boukri
 */
#include "PosteTravail.h"

#include <iostream>
#include <stdexcept>

PosteTravail::PosteTravail(const std::string& numeroSerie, const std::string& marque,
                           const std::string& modele, int annee, double prix,
                           const std::string& os, int ramGo,
                           const std::string& utilisateur)
    : Equipement(numeroSerie, marque, modele, annee, prix),
      os_(os), ramGo_(ramGo), utilisateur_(utilisateur) {
    if (ramGo_ <= 0) throw std::invalid_argument("RAM invalide");
}

void PosteTravail::affecterUtilisateur(const std::string& nom) {
    utilisateur_ = nom.empty() ? "Non affecte" : nom;
}

const std::string& PosteTravail::getUtilisateur() const { return utilisateur_; }

double PosteTravail::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    double cout = 0.05 * getPrixAchat();
    if (ramGo_ > 32) cout += 25.0;
    return cout;
}

std::string PosteTravail::getCategorie() const { return "Poste de travail"; }

void PosteTravail::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  Details: OS=" << os_ << " | RAM=" << ramGo_
              << " Go | Utilisateur=" << utilisateur_ << '\n';
}
