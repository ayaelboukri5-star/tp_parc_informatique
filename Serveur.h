#ifndef SERVEUR_H
#define SERVEUR_H

#include "Equipement.h"

/**
 * @brief Serveur : 10 % du prix, +15 DH par coeur au-dela de 16.
 */
class Serveur : public Equipement {
public:
    Serveur(const std::string& numeroSerie, const std::string& marque,
            const std::string& modele, int annee, double prix,
            int nbCoeurs, double stockageTo, bool estVirtualise);

    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
    void afficherInfos() const override;

private:
    int nbCoeurs_;
    double stockageTo_;
    bool estVirtualise_;
};

#endif
