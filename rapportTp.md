# TP4 : Gestion d'un parc informatique
Aya Al Boukri, CI1

## Partie 1 : analyse et modélisation

**1.1.a** En C, on utilise une `struct` avec un champ `type` et une `union` des données propres à chaque catégorie. Rien n'oblige à lire le membre de l'union qui correspond à `type` : une erreur donne des valeurs incohérentes, voire un comportement indéfini. Des structures distinctes évitent cela mais dupliquent le code et empêchent une collection unique. Chaque traitement exige des `switch`, et la mémoire (`malloc`/`free`) se gère à la main.

**1.1.b** Une seule fonction `coutMaintenance(const Equipement*)` avec un `switch(type)`. Ajouter un onduleur oblige à modifier l'enum, l'union, ce switch et tous les autres. Un oubli passe facilement inaperçu.

**1.1.c** En C, avec une struct déclarée dans le `.h`, n'importe quel code peut écrire `e.etat = EN_SERVICE;` (un type opaque limiterait ce risque). En C++, `etat_` est privé : la seule voie est `changerEtat()`, qui refuse tout changement après la réforme.

**1.2 Classes**

| Classe | Rôle | Attributs | Méthodes principales |
|---|---|---|---|
| Equipement | base abstraite | id, numeroSerie, marque, modele, annee, prix, etat | changerEtat, afficherInfos, calculerCoutMaintenance, getCategorie |
| PosteTravail | poste utilisateur | os, ramGo, utilisateur | affecterUtilisateur |
| Serveur | hébergement et calcul | nbCoeurs, stockageTo, estVirtualise | redéfinitions |
| EquipementReseau | interconnexion | nbPorts, debitGbps, adresseIP | redéfinitions |
| ParcInformatique | gestion de la collection | vector de unique_ptr | ajouter, rechercher, supprimer, afficher, totaux |

**1.3** Voir `conception.txt`.

## Partie 2 : encapsulation

**2.2** Tous les getters sont `const` : ils ne modifient pas l'objet et restent utilisables sur un objet ou une référence constante. `changerEtat` lève `std::logic_error` si l'équipement est hors service. Le numéro de série est validé à la construction et n'a pas de setter : le modifier après l'ajout pourrait casser son unicité dans le parc.

**2.3** L'id est un invariant : unique et stable pendant toute la vie de l'objet. Un `setId` public permettrait de créer des doublons et de fausser la recherche et la suppression.

## Partie 3 : cycle de vie

**3.4** La liste d'initialisation construit directement l'attribut. Une affectation dans le corps intervient après que l'attribut a déjà été initialisé (par défaut pour un objet). La liste est obligatoire, par exemple, pour un attribut `const`, une référence, un membre sans constructeur par défaut ou une classe mère sans constructeur par défaut.

La partie 2 demande une classe `Equipement` instanciable, puis la partie 5 la rend abstraite. Le code rendu correspond à la version finale : les tests passent donc par les classes dérivées.

## Partie 4 : héritage

**4.4** `protected` rend un membre accessible à la classe et à ses dérivées, mais pas au code extérieur. Garder les attributs `private` empêche une dérivée de contourner les contrôles (par exemple remettre en service un équipement réformé) et permet de changer la représentation interne sans toucher aux dérivées.

## Partie 5 : polymorphisme

**5.2** Détruire un `Serveur` via un `Equipement*` sans destructeur virtuel est un **comportement indéfini**. En pratique, le destructeur de `Serveur` peut ne pas être appelé, ce qui provoque des fuites de ressources, mais le standard ne garantit rien.

**5.4** Aucune modification de `ParcInformatique`. On crée `ImprimanteReseau : public Equipement` qui implémente `calculerCoutMaintenance`, `getCategorie` et `afficherInfos`. Le parc ne connaît que l'interface de base (principe ouvert/fermé). Seuls le code qui crée les objets et le Makefile changent.

## Partie 6 : complexité et synthèse

**6.2.a**

| Opération | Pire cas | Raison |
|---|---|---|
| ajouterEquipement | O(n) | recherche du doublon, puis push_back (O(1) amorti, O(n) en cas de réallocation) |
| rechercherParId | O(n) | parcours linéaire |
| supprimerEquipement | O(n) | recherche et décalage |
| calculerCoutTotalMaintenance | O(n) | un appel par équipement |

La complexité spatiale du parc est O(n).

**6.2.b** `std::unordered_map<int, std::unique_ptr<Equipement>>` : recherche en O(1) en moyenne, O(n) au pire. Pour garder l'ajout rapide, ajouter un `std::unordered_set<std::string>` des numéros de série. `std::map` garantirait O(log n).

**6.2.c** La vtable donne le coût d'un seul appel : O(1), indépendant de n. Le parcours fait n appels, donc O(n). La virtualité ajoute un facteur constant sans changer la classe de complexité.

**6.3 Synthèse**
- **Sécurité des données :** en C, une struct visible peut être modifiée partout. En C++, les attributs privés, les constructeurs et les méthodes contrôlées protègent les règles métier.
- **Lisibilité :** le C repose sur des `switch` répétés selon le type. En C++, chaque classe regroupe ses données et son comportement.
- **Mémoire :** en C, chaque `malloc` demande un `free` explicite, avec des risques de fuite ou de double libération. En C++, `unique_ptr` et les destructeurs libèrent automatiquement (RAII).
- **Évolution :** en C, un nouveau type oblige à modifier l'existant. En C++, on ajoute une classe dérivée et le gestionnaire reste inchangé.
- **Contrepartie :** la POO demande une conception préalable et ajoute un léger coût d'indirection, généralement négligeable ici.