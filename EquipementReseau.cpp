/**
 * @file EquipementReseau.cpp
 * @brief Implementation de la classe EquipementReseau.
 * @author Aya Al Boukri
 */
#include "EquipementReseau.h"

#include <iostream>
#include <stdexcept>

EquipementReseau::EquipementReseau(const std::string& numeroSerie, const std::string& marque,
                                   const std::string& modele, int annee, double prix,
                                   int nbPorts, double debitGbps,
                                   const std::string& adresseIP)
    : Equipement(numeroSerie, marque, modele, annee, prix),
      nbPorts_(nbPorts), debitGbps_(debitGbps), adresseIP_(adresseIP) {
    if (nbPorts_ <= 0) throw std::invalid_argument("Nombre de ports invalide");
    if (debitGbps_ <= 0) throw std::invalid_argument("Debit invalide");
}

double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    double cout = 0.07 * getPrixAchat();
    if (debitGbps_ >= 10.0) cout += 5.0 * nbPorts_;
    return cout;
}

std::string EquipementReseau::getCategorie() const { return "Equipement reseau"; }

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  Details: Ports=" << nbPorts_ << " | Debit=" << debitGbps_
              << " Gbps | IP Admin=" << adresseIP_ << '\n';
}