
# FTT - Fortnite Trigger Tool

<p align="center">
  <strong>Un utilitaire léger de gestion des entrées clavier et souris.</strong>
  <br>
  Conçu pour être rapide, simple et peu gourmand en ressources système.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Plateforme-Windows-blue" alt="Windows">
  <img src="https://img.shields.io/badge/Licence-CC_BY--NC--SA_4.0-green" alt="CC BY-NC-SA 4.0">
</p>

---

## Présentation

**FTT (Fortnite Trigger Tool)** est un utilitaire conçu pour gérer des entrées clavier et souris à partir d'une touche configurable.

Le projet se compose de trois éléments complémentaires :

- **FTT** : application principale.
- **Config** : fichier de configuration personnalisable.
- **FTT Key Detector** : détecteur de codes numériques des touches.

L'objectif est de proposer un outil simple, léger et efficace, sans fonctionnalités superflues.

## Fonctionnalités

- Application principale conçue pour être extrêmement légère.
- Consommation minimale des ressources système.
- Configuration personnalisable via un fichier JSON.
- Détection des entrées clavier.
- Gestion des entrées clavier et souris.
- Identification des codes numériques des touches.
- Exécution dans une fenêtre d'invite de commandes (CMD).

## Les composants

### 1. FTT - Application principale

L'application surveille une touche définie dans le fichier de configuration.

**Lors de l'appui sur la touche configurée :**

1. Maintient l'appui de la touche correspondante.
2. Attend un délai de 2 millisecondes.
3. Simule un appui sur le bouton gauche de la souris.

**Lors du relâchement :**

1. Relâche le bouton gauche de la souris.
2. Relâche la touche du clavier correspondante.

### 2. Configuration

L'application utilise un fichier `config.json` pour définir la touche d'activation.

Exemple :

```json
{"key": 70}
```

La valeur `70` correspond à la touche F (code Virtual-Key Windows).

Il suffit de modifier cette valeur pour changer la touche d'activation sans modifier le programme.

### 3. FTT Key Detector

Un utilitaire complémentaire permettant de détecter les touches pressées sur le clavier et d'afficher leur code numérique Virtual-Key.

Il permet notamment de :

- Identifier facilement une touche.
- Obtenir son code numérique.
- Configurer FTT sans avoir à mémoriser les codes clavier.

## Performances et fonctionnement

FTT a été développé avec une attention particulière portée à la légèreté et à la rapidité.

| Caractéristique | Description |
|---|---|
| Consommation CPU | Minimisée |
| Consommation RAM | Minimisée |
| Délai configuré | 2 ms |
| Interface | Invite de commandes (CMD) |
| Configuration | JSON |
| Fonctionnement | Fenêtre visible |

## Compatibilité Fortnite

FTT a été conçu pour des cas d'utilisation liés à Fortnite.

**Avertissement :**

FTT est un projet indépendant. Il n'est ni affilié, ni associé, ni approuvé par Epic Games.

- Le logiciel n'est pas officiellement autorisé par Epic Games.
- Certaines fonctionnalités peuvent être considérées comme des macros ou des automatisations interdites par les règles de Fortnite.
- Son utilisation avec Fortnite peut entraîner des sanctions sur le compte utilisateur.
- Chaque utilisateur est responsable de vérifier les règles applicables avant toute utilisation.

L'utilisation du logiciel se fait aux risques et sous la responsabilité de l'utilisateur.

## Créateur

FTT est un projet développé par **[Bok Jhuk]**.

Toute redistribution doit conserver la mention du créateur original ainsi que le lien vers le dépôt d'origine.

## Licence

Ce projet est distribué sous licence :

**Creative Commons Attribution - Pas d'Utilisation Commerciale - Partage dans les Mêmes Conditions 4.0 International (CC BY-NC-SA 4.0).**

Les principales conditions sont :

- **BY (Attribution)** : obligation de créditer le créateur original et de fournir un lien vers la source.
- **NC (Pas d'Utilisation Commerciale)** : aucune utilisation commerciale n'est autorisée.
- **SA (Partage dans les Mêmes Conditions)** : toute adaptation redistribuée doit être publiée sous la même licence.

Texte officiel de la licence :

https://creativecommons.org/licenses/by-nc-sa/4.0/deed.fr

## Avertissement général

Ce logiciel est fourni "en l'état", sans garantie d'aucune sorte.
