/**
 * @file main.cpp
 * @brief Programme de demonstration et de test.
 * @author Aya Al Boukri
 */
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>

#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"

/**
 * @brief Affiche le recapitulatif financier du parc.
 */
static void afficherFinances(const ParcInformatique& parc) {
    std::cout << std::fixed << std::setprecision(2)
              << "Equipements actifs en memoire : " << Equipement::getNbEquipementsActifs()
              << "\nCout total d'acquisition      : " << parc.calculerCoutTotalAcquisition()
              << " DH\nCout annuel de maintenance    : " << parc.calculerCoutTotalMaintenance()
              << " DH\n";
}

/**
 * @brief Tests : cycle de vie, maintenance, etats et donnees invalides.
 */
static void testsUnitaires() {
    std::cout << "=== CYCLE DE VIE ===\n";
    std::cout << "Avant le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
    Equipement::activerTrace(true);
    {
        PosteTravail pile("T-001", "HP", "ProBook", 2024, 8000, "Windows 11", 16);
        auto tas = std::make_unique<Serveur>("T-002", "Dell", "R650", 2023, 50000, 8, 4.0, false);
        PosteTravail copie(pile);
        std::cout << "Dans le bloc : " << Equipement::getNbEquipementsActifs()
                  << " | id original=" << pile.getId() << " id copie=" << copie.getId() << '\n';
    }
    Equipement::activerTrace(false);
    std::cout << "Apres le bloc : " << Equipement::getNbEquipementsActifs() << '\n';

    std::cout << "\n=== MAINTENANCE ET ETATS ===\n";
    Serveur s8("T-003", "HPE", "DL360", 2024, 60000, 8, 4.0, false);
    Serveur s32("T-004", "HPE", "DL380", 2024, 60000, 32, 8.0, true);
    std::cout << "Serveur 8 coeurs  : " << s8.calculerCoutMaintenance() << " DH\n";
    std::cout << "Serveur 32 coeurs : " << s32.calculerCoutMaintenance() << " DH\n";
    s32.changerEtat(EtatEquipement::EN_MAINTENANCE);
    s32.changerEtat(EtatEquipement::HORS_SERVICE);
    std::cout << "Hors service      : " << s32.calculerCoutMaintenance() << " DH\n";
    try {
        s32.changerEtat(EtatEquipement::EN_SERVICE);
    } catch (const std::logic_error& ex) {
        std::cout << "Remise en service refusee : " << ex.what() << '\n';
    }

    std::cout << "\n=== DONNEES INVALIDES ===\n";
    try {
        PosteTravail p("T-005", "HP", "X", 2024, -10, "Linux", 8);
    } catch (const std::invalid_argument& ex) {
        std::cout << "Refus : " << ex.what() << '\n';
    }
    try {
        PosteTravail p("", "HP", "X", 2024, 5000, "Linux", 8);
    } catch (const std::invalid_argument& ex) {
        std::cout << "Refus : " << ex.what() << '\n';
    }
}

/**
 * @brief Lance les tests puis le scenario complet de la Partie 6.
 */
int main() {
    testsUnitaires();

    ParcInformatique parc;
    auto pc1 = std::make_unique<PosteTravail>("DELL-2024-001", "Dell", "Latitude 5540",
                                              2024, 14000, "Ubuntu 24.04 LTS", 64);
    const int idPc = pc1->getId();
    parc.ajouterEquipement(std::move(pc1));
    parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "LEN-2023-002", "Lenovo", "ThinkPad T14", 2023, 11000, "Windows 11", 16));

    auto srv1 = std::make_unique<Serveur>("HPE-SRV-104", "HPE", "ProLiant DL380",
                                          2023, 65000, 32, 8.0, true);
    const int idSrv = srv1->getId();
    parc.ajouterEquipement(std::move(srv1));
    parc.ajouterEquipement(std::make_unique<Serveur>(
        "DELL-SRV-201", "Dell", "PowerEdge R650", 2024, 48000, 16, 4.0, false));

    auto sw = std::make_unique<EquipementReseau>("CSCO-SW-09", "Cisco", "Catalyst 9200",
                                                 2022, 22000, 48, 10.0, "192.168.10.1");
    const int idSw = sw->getId();
    parc.ajouterEquipement(std::move(sw));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "UBQ-AP-03", "Ubiquiti", "U6 Pro", 2025, 2000, 2, 1.0, "192.168.10.20"));

    std::cout << "\n=== DOUBLON ===\n";
    const bool ok = parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "DELL-2024-001", "Dell", "Autre", 2025, 9000, "Windows 11", 8));
    std::cout << (ok ? "Ajoute (ERREUR)" : "Numero de serie deja existant : ajout refuse") << '\n';

    // dynamic_cast : affecterUtilisateur n'existe que pour un PosteTravail
    if (auto* poste = dynamic_cast<PosteTravail*>(parc.rechercherParId(idPc)))
        poste->affecterUtilisateur("M. Ben Abdellah");
    if (Equipement* e = parc.rechercherParId(idSrv))
        e->changerEtat(EtatEquipement::EN_MAINTENANCE);
    if (Equipement* e = parc.rechercherParNumeroSerie("CSCO-SW-09"))
        e->changerEtat(EtatEquipement::HORS_SERVICE);

    parc.afficherInventaire();
    parc.afficherParEtat(EtatEquipement::EN_SERVICE);

    std::cout << "\n=== RECAPITULATIF ===\n";
    afficherFinances(parc);

    std::cout << "\n=== SUPPRESSION #" << idSw << " ===\n";
    std::cout << (parc.supprimerEquipement(idSw) ? "Supprime" : "Introuvable") << '\n';
    std::cout << "Seconde tentative : "
              << (parc.supprimerEquipement(idSw) ? "Supprime" : "Introuvable") << '\n';
    afficherFinances(parc);
    return 0;
}