/**
 * @file Serveur.cpp
 * @brief Implementation de la classe Serveur.
 * @author Aya Al Boukri
 */
#include "Serveur.h"

#include <iostream>
#include <stdexcept>

Serveur::Serveur(const std::string& numeroSerie, const std::string& marque,
                 const std::string& modele, int annee, double prix,
                 int nbCoeurs, double stockageTo, bool estVirtualise)
    : Equipement(numeroSerie, marque, modele, annee, prix),
      nbCoeurs_(nbCoeurs), stockageTo_(stockageTo), estVirtualise_(estVirtualise) {
    if (nbCoeurs_ <= 0) throw std::invalid_argument("Nombre de coeurs invalide");
    if (stockageTo_ <= 0) throw std::invalid_argument("Stockage invalide");
}

double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    double cout = 0.10 * getPrixAchat();
    if (nbCoeurs_ > 16) cout += 15.0 * (nbCoeurs_ - 16);
    return cout;
}

std::string Serveur::getCategorie() const { return "Serveur"; }

void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  Details: CPU=" << nbCoeurs_ << " coeurs | Stockage=" << stockageTo_
              << " To | Virtualise=" << (estVirtualise_ ? "Oui" : "Non") << '\n';
}
