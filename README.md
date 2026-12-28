# Simulation de Vie — Savane Africaine

Projet réalisé en langage C avec SDL2

# Présentation du projet

Ce projet est une simulation de vie inspirée d’un écosystème de savane africaine. Le joueur observe une population d’animaux évoluer dans un environnement dynamique où chaque individu agit selon ses besoins : se déplacer, chercher de la nourriture, fuir, chasser, se reproduire, vieillir et survivre.

L’objectif est de reproduire un système vivant où les interactions entre espèces influencent naturellement l’équilibre global de l’écosystème.

Le projet possède une interface inspirée des jeux vidéo comprenant :

- un menu principal
- une introduction narrative
- une simulation interactive
- un système de réglages
- un HUD interactif

---

# Fonctionnalités implémentées

- Déplacement autonome des individus
- Gestion de la faim
- Gestion de l’énergie
- Gestion du repos
- Recherche de nourriture
- Chasse automatique des proies
- Fuite automatique des gazelles
- Reproduction intelligente
- Apparition de lionceaux et de faons
- Héritage génétique
- Croissance automatique vers l’âge adulte
- Vieillissement
- Mort naturelle
- Mort par faim
- Repousse de l’herbe
- HUD dynamique
- Système musical
- Effets sonores
- Réutilisation des cases d’animaux morts
- Régulation automatique des populations
- Mécanisme de sauvegarde de l’espèce chez les lions
- Équilibrage dynamique de l’écosystème

---

# Monde simulé

L’univers simulé représente une savane contenant :

- différentes espèces
- des ressources alimentaires
- des interactions biologiques
- un équilibre prédateur / proie

Dimensions :

LARGEUR = 1280

HAUTEUR = 720

---

# Espèces présentes

## Lions

Les lions représentent les prédateurs.

Comportements :

- déplacement autonome
- chasse des gazelles
- gestion de la faim
- gestion de l'énergie
- repos
- reproduction
- vieillissement
- mort naturelle
- mort par épuisement
- recherche active d’un partenaire en cas de danger d’extinction
- régulation automatique de population

Cycle de vie :

Lionceau → Lion adulte → Lion âgé → Mort

Deux sexes :

- mâle
- femelle

---

## Gazelles

Les gazelles représentent les proies.

Comportements :

- déplacement autonome
- fuite devant les lions
- recherche d’herbe
- alimentation
- repos
- reproduction
- vieillissement
- mort naturelle
- mort par manque d’énergie

Cycle de vie :

Faon → Gazelle adulte → Gazelle âgée → Mort

Deux sexes :

- mâle
- femelle

---

## Herbe

L’herbe représente la ressource alimentaire primaire.

Fonctionnalités :

- apparition dans la carte
- consommation par les gazelles
- disparition temporaire
- repousse automatique

---

# Intelligence artificielle simplifiée

Les comportements évoluent selon l’état de chaque individu.

## Gazelles

Si un lion est proche :

→ fuite

Si faim importante :

→ recherche d’herbe

Si énergie faible :

→ repos

---

## Lions

Si faim faible :

→ déplacement classique

Si faim importante :

→ chasse

Si énergie faible :

→ repos

Si la population devient critique :

→ recherche active d’un partenaire

---

# Système de faim

Chaque individu possède :

- faim
- énergie
- compteurFaim

La faim augmente progressivement.

Conséquences possibles :

- baisse d’énergie
- ralentissement
- repos forcé
- mort

---

# Vieillissement

Chaque individu possède :

age

Les jeunes grandissent automatiquement :

Faon → adulte

Lionceau → adulte

À partir d’un certain âge :

- ralentissement des déplacements
- vieillissement naturel
- mort naturelle

Les textures changent automatiquement selon l’âge.

---

# Reproduction

Deux individus peuvent se reproduire sous certaines conditions :

- vivant
- sexe différent
- suffisamment proches
- âge adulte atteint
- délai de reproduction terminé

Des mécanismes d’équilibrage ont été ajoutés afin d’éviter les explosions de population.

Chez les lions :

- reproduction libre lorsque la population devient faible
- réduction progressive des naissances lorsque la population augmente
- comportement de sauvegarde de l’espèce lorsqu’il reste peu de lions

Lorsque moins de 5 lions survivent, ceux-ci cherchent activement un partenaire afin d’éviter une extinction totale.

Les nouveaux individus apparaissent directement dans la simulation sous forme de lionceaux ou de faons.

---

# Héritage génétique

Les nouveaux individus héritent partiellement des caractéristiques de leurs parents.

Exemple :

vitesseBebe = (vitesseParent1 + vitesseParent2) / 2

Une légère mutation aléatoire est ajoutée.

---

# Fonctionnement de l’écosystème

La simulation repose sur des événements semi-aléatoires :

- déplacements
- rencontres
- chasse
- reproduction
- comportements
- vieillissement
- régulation des populations

Chaque exécution produit un résultat différent.

Exemples observés :

- forte augmentation des gazelles
- domination temporaire des lions
- baisse des ressources alimentaires
- équilibre durable
- fluctuations naturelles de populations

Un système de régulation a été ajouté afin d’éviter :

- les extinctions artificielles
- les explosions permanentes de population
- les populations bloquées au maximum

---

# HUD interactif

Un bouton :

?

permet d’afficher ou masquer les informations.

Le HUD affiche :

- nombre de lions vivants
- nombre de gazelles vivantes
- nombre d’herbes disponibles
- classement des espèces
- vitesse de simulation
- état lecture / pause

---

# Optimisations techniques

Plusieurs optimisations ont été ajoutées :

- réutilisation des cases mémoire laissées par les animaux morts
- limitation des calculs inutiles
- équilibre automatique des populations
- limitation des comportements extrêmes
- régulation de la surpopulation

Ces mécanismes permettent à la simulation de fonctionner longtemps sans extinction artificielle.

---

# Bibliothèques utilisées

- SDL2
- SDL_image
- SDL_ttf
- SDL_mixer

---

# Objectifs pédagogiques

Ce projet a permis de travailler :

- programmation C
- SDL2
- structures
- pointeurs
- tableaux
- gestion mémoire
- événements clavier/souris
- intelligence artificielle simple
- simulation comportementale
- architecture logicielle
- équilibrage algorithmique
- gestion d’un écosystème dynamique

---

Projet réalisé dans le cadre d’un projet de simulation informatique.