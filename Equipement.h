/**
 * @file Equipement.h
 * @brief Declaration de la classe abstraite Equipement.
 * @author Aya Al Boukri
 */
#ifndef EQUIPEMENT_H
#define EQUIPEMENT_H

#include <string>

/**
 * @brief Etats possibles d'un equipement.
 */
enum class EtatEquipement { EN_SERVICE, EN_MAINTENANCE, HORS_SERVICE };

/**
 * @brief Convertit un etat en texte lisible.
 * @param etat Etat a convertir.
 * @return Libelle de l'etat.
 */
std::string etatToString(EtatEquipement etat);

// Classe de base abstraite (Partie 5)
/**
 * @brief Classe de base abstraite de tous les equipements.
 * 
 * Invariants : id unique, numero de serie non vide, prix > 0,
 * et un equipement HORS_SERVICE ne change plus d'etat.
 */
class Equipement {
public:
    /**
     * @brief Construit un equipement EN_SERVICE avec un id automatique.
     * @throw std::invalid_argument si le numero de serie est vide,
     *        l'annee < 1990 ou le prix <= 0.
     */
    Equipement(const std::string& numeroSerie, const std::string& marque,
               const std::string& modele, int anneeAcquisition, double prixAchat);
    /**
     * @brief Constructeur de copie : la copie recoit un nouvel id.
     */
    Equipement(const Equipement& autre);              // nouvel id pour la copie
    Equipement& operator=(const Equipement&) = delete; // l'id ne doit jamais etre ecrase
    /**
     * @brief Destructeur virtuel : decremente le compteur d'objets.
     */
    virtual ~Equipement();

    /**
     * @name Accesseurs (ne modifient pas l'objet)
     */
    int getId() const;
    const std::string& getNumeroSerie() const;
    const std::string& getMarque() const;
    const std::string& getModele() const;
    int getAnneeAcquisition() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;

    /**
     * @brief Modifie le prix d'achat.
     * @param prix Nouveau prix en DH.
     * @throw std::invalid_argument si prix <= 0.
     */
    void setPrixAchat(double prix);          // std::invalid_argument si <= 0
    /**
     * @brief Change l'etat de l'equipement.
     * @param nouvel Nouvel etat.
     * @throw std::logic_error si l'equipement est HORS_SERVICE.
     */
    void changerEtat(EtatEquipement nouvel); // std::logic_error si HORS_SERVICE

    /**
     * @brief Cout annuel de maintenance en DH (0 si HORS_SERVICE).
     */
    virtual double calculerCoutMaintenance() const = 0;
    /**
     * @brief Nom de la categorie.
     */
    virtual std::string getCategorie() const = 0;
    /**
     * @brief Affiche la partie commune de la fiche technique.
     */
    virtual void afficherInfos() const;

    /**
     * @brief Nombre d'objets Equipement presents en memoire.
     */
    static int getNbEquipementsActifs();
    /**
     * @brief Active ou desactive la trace de destruction.
     */
    static void activerTrace(bool active);

private:
    int id_;
    std::string numeroSerie_;
    std::string marque_;
    std::string modele_;
    int anneeAcquisition_;
    double prixAchat_;
    EtatEquipement etat_;

    static int prochainId_;
    static int nbEquipementsActifs_;
    static bool trace_;
};

#endif