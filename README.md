# NAVIX — Système intelligent de navigation robotique

## 1. Présentation du projet

**NAVIX** est un projet académique réalisé dans le cadre de la formation d'ingénieur à l'École Nationale des Sciences de l'Informatique (ENSI).

Développé en langage C, ce projet consiste à concevoir un système de gestion des commandes et de navigation pour un robot mobile.

Le système permet de gérer les déplacements normaux, de traiter les situations d'urgence, de simuler la détection des obstacles et d'organiser l'exécution des commandes selon leur niveau de priorité.

## 2. Objectifs du projet

- Gérer deux niveaux de priorité pour les commandes.
- Traiter les commandes urgentes immédiatement.
- Exécuter les commandes normales en séquence.
- Simuler la détection des obstacles.
- Assurer une gestion organisée des déplacements du robot.
- Enregistrer et suivre l'historique des actions.

## 3. Tâches principales réalisées

### Tâche 1 : Structure des commandes

- Gestion des attributs : type, durée, vitesse et priorité.
- Définition des types de mouvement :
  - AVANCER
  - RECULER
  - TOURNER_GAUCHE
  - TOURNER_DROITE
  - ARRET_URGENCE
- Définition de deux niveaux de priorité : NORMALE et URGENTE.

### Tâche 2 : Système de double file

- Implémentation d'une file pour les commandes normales.
- Implémentation d'une file pour les commandes urgentes.
- Utilisation du principe d'une file dynamique (chainée)
- Développement des fonctions :
  - `ajouter_commande_normale()`
  - `ajouter_commande_urgente()`
  - `prendre_prochaine_commande()`

### Tâche 3 : Simulation des capteurs

- Simulation de la détection d'obstacles.
- Détection d'un obstacle et déclenchement automatique d'une commande ARRET_URGENCE.
- Ajout de commandes de contournement après l'arrêt.

### Tâche 4 : Exécuteur de commandes

- Vérification prioritaire de la file des commandes urgentes.
- Exécution d'une commande normale lorsque la file urgente est vide.
- Affichage des commandes exécutées et de leurs caractéristiques.
- Gestion de l'exécution séquentielle des commandes.

### Tâche 5 : Journal des événements

- Enregistrement des commandes exécutées.
- Ajout d'un horodatage pour chaque action.
- Identification des commandes urgentes dans le journal.

## 4. Tâches supplémentaires et améliorations apportées

Au-delà des exigences initiales du cahier des charges, plusieurs fonctionnalités ont été ajoutées afin d'améliorer les capacités de NAVIX.

### 4.1 Navigation intelligente

- Exploitation des distances détectées pour analyser l'environnement.
- Comparaison des directions disponibles.
- Choix d'une direction en fonction de l'espace disponible.
- Gestion du contournement des obstacles.

### 4.2 Gestion des états du robot

- Introduction de plusieurs états :
  - ROBOT_PRET
  - ROBOT_EN_MOUVEMENT
  - ROBOT_ARRET_URGENCE
- Mise à jour de l'état du robot selon les commandes exécutées.
- Affichage de l'état actuel du robot.

### 4.3 Interface utilisateur personnalisée

- Développement d'une interface console sous Windows.
- Utilisation de couleurs pour distinguer les informations et les alertes.
- Organisation et centrage des menus.
- Affichage structuré des informations du système.

### 4.4 Suivi des files de commandes

- Affichage du nombre de commandes normales.
- Affichage du nombre de commandes urgentes.
- Calcul et affichage du nombre total de commandes en attente.
- Actualisation des informations relatives aux files.

### 4.5 Statistiques

- Suivi du nombre de commandes exécutées.
- Consultation des statistiques du système.

## 5. Technologies et outils utilisés

- **Langage de programmation :** C
- **Structures de données :** files.
- **Environnement de développement :** Code::Blocks.
- **Système d'exploitation :** Windows.
- **Bibliothèque système :** API Windows (`windows.h`).

## 6. Organisation du projet

Le projet est organisé en plusieurs modules afin de séparer les différentes responsabilités :

| Module | Responsabilité |
|---|---|
| `main` | Programme principal et menu |
| `commande` | Définition des commandes |
| `file` | Gestion des files chaînées |
| `gestionnaire` | Gestion des priorités et des commandes |
| `capteur` | Simulation des capteurs |
| `moteur` | Exécution des commandes et états du robot |
| `simulation` | Logique de simulation et navigation |
| `interface` | Interface utilisateur |
| `journal` | Enregistrement des événements |
| `statistiques` | Suivi des statistiques |

## 7. Compilation et exécution

1. Télécharger ou cloner le dépôt GitHub.
2. Ouvrir le fichier `ROBOT ENSI.cbp` avec Code::Blocks.
3. Compiler le projet.
4. Exécuter le programme.

**Remarque :** le projet utilise l'API Windows et est destiné à un environnement Windows.

## 8. Cadre académique

Projet réalisé dans le cadre de la formation d'ingénieur à l'École Nationale des Sciences de l'Informatique (ENSI).

**NAVIX — Intelligent Robotic Navigation System**
