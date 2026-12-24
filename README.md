# Gestion d'un parc informatique (C++17)

TP du module **Programmation C avancée et complexité**, année 2026-2027.

Application console qui gère l'inventaire d'un parc informatique : postes de travail, serveurs et équipements réseau.

## Fonctionnalités

- Ajout d'un équipement avec unicité du numéro de série
- Recherche par identifiant ou numéro de série
- Changement d'état (en service, en maintenance, hors service)
- Suppression et affichage de l'inventaire, complet ou filtré par état
- Calcul du coût d'acquisition et du coût annuel de maintenance

## Concepts utilisés

Encapsulation, héritage, polymorphisme, classe abstraite, membres statiques, `std::unique_ptr`, `std::vector` et exceptions.

## Structure

| Fichiers | Rôle |
|---|---|
| `Equipement.h / .cpp` | Classe de base abstraite |
| `PosteTravail.h / .cpp` | Poste de travail |
| `Serveur.h / .cpp` | Serveur |
| `EquipementReseau.h / .cpp` | Équipement réseau |
| `ParcInformatique.h / .cpp` | Gestionnaire du parc |
| `main.cpp` | Tests et scénario de démonstration |
| `conception.txt` | Diagramme de classes |
| `rapportTp.md` | Réponses aux questions |

## Coût annuel de maintenance

| Catégorie | Règle |
|---|---|
| Poste de travail | 5 % du prix, +25 DH si RAM > 32 Go |
| Serveur | 10 % du prix, +15 DH par cœur au-delà de 16 |
| Équipement réseau | 7 % du prix, +5 DH par port si débit ≥ 10 Gbps |

Un équipement hors service a un coût nul.

## Compilation et exécution

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic *.cpp -o gestion_parc
./gestion_parc
```

Sous Windows (PowerShell) : `.\gestion_parc.exe`

## Auteur

Aya Al Boukri
