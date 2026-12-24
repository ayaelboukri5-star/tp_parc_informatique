/**
 * @file Equipement.cpp
 * @brief Implementation de la classe Equipement.
 * @author Aya Al Boukri
 */
#include "Equipement.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

int Equipement::prochainId_ = 1;
int Equipement::nbEquipementsActifs_ = 0;
bool Equipement::trace_ = false;

std::string etatToString(EtatEquipement etat) {
    switch (etat) {
        case EtatEquipement::EN_SERVICE:     return "En service";
        case EtatEquipement::EN_MAINTENANCE: return "En maintenance";
        case EtatEquipement::HORS_SERVICE:   return "Hors service";
    }
    return "Inconnu";
}

Equipement::Equipement(const std::string& numeroSerie, const std::string& marque,
                       const std::string& modele, int anneeAcquisition, double prixAchat)
    : id_(0), numeroSerie_(numeroSerie), marque_(marque), modele_(modele),
      anneeAcquisition_(anneeAcquisition), prixAchat_(prixAchat),
      etat_(EtatEquipement::EN_SERVICE) {
    if (numeroSerie_.empty())
        throw std::invalid_argument("Numero de serie vide");
    if (anneeAcquisition_ < 1990)
        throw std::invalid_argument("Annee d'acquisition anterieure a 1990");
    if (prixAchat_ <= 0)
        throw std::invalid_argument("Prix d'achat negatif ou nul");
    // Attribue apres validation : un objet refuse ne consomme pas d'id
    id_ = prochainId_++;
    ++nbEquipementsActifs_;
}

Equipement::Equipement(const Equipement& autre)
    : id_(prochainId_++), numeroSerie_(autre.numeroSerie_), marque_(autre.marque_),
      modele_(autre.modele_), anneeAcquisition_(autre.anneeAcquisition_),
      prixAchat_(autre.prixAchat_), etat_(autre.etat_) {
    ++nbEquipementsActifs_;
}

Equipement::~Equipement() {
    --nbEquipementsActifs_;
    if (trace_) std::cout << "  [trace] destruction de l'equipement #" << id_ << '\n';
}

int Equipement::getId() const { return id_; }
const std::string& Equipement::getNumeroSerie() const { return numeroSerie_; }
const std::string& Equipement::getMarque() const { return marque_; }
const std::string& Equipement::getModele() const { return modele_; }
int Equipement::getAnneeAcquisition() const { return anneeAcquisition_; }
double Equipement::getPrixAchat() const { return prixAchat_; }
EtatEquipement Equipement::getEtat() const { return etat_; }

void Equipement::setPrixAchat(double prix) {
    if (prix <= 0) throw std::invalid_argument("Prix d'achat negatif ou nul");
    prixAchat_ = prix;
}

void Equipement::changerEtat(EtatEquipement nouvel) {
    if (etat_ == EtatEquipement::HORS_SERVICE)
        throw std::logic_error("Equipement reforme : changement d'etat interdit");
    etat_ = nouvel;
}

void Equipement::afficherInfos() const {
    std::cout << "[ID #" << id_ << "] " << getCategorie() << " | SN: " << numeroSerie_
              << " | " << marque_ << ' ' << modele_ << " (" << anneeAcquisition_ << ")\n"
              << std::fixed << std::setprecision(2)
              << "  Etat: " << etatToString(etat_)
              << " | Prix achat: " << prixAchat_ << " DH"
              << " | Maintenance/an: " << calculerCoutMaintenance() << " DH\n";
}

int Equipement::getNbEquipementsActifs() { return nbEquipementsActifs_; }
void Equipement::activerTrace(bool active) { trace_ = active; }