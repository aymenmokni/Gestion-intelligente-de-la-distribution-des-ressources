# 🚀 PROJETC – Système de Gestion des Ressources

<div align="center">

<img src="sticker.png" width="450" alt="The Click Team">

### Resource Management System | C Programming Project

Developed by The Click Team ❤️

</div>

---

## 📌 Présentation du projet

PROJETC est une application développée en langage C permettant de gérer et de suivre les ressources, les bénéficiaires, les demandes et les distributions.

Ce projet vise à faciliter la gestion des ressources à travers différentes structures de données et des fonctionnalités intelligentes.

## 🎯 Objectifs

- Gérer les ressources disponibles.
- Gérer les bénéficiaires.
- Organiser les demandes selon leur ordre d'arrivée.
- Suivre les distributions effectuées.
- Faciliter les échanges de ressources.
- Détecter les anomalies et générer des alertes.
- Consulter les statistiques et l'historique.

## ✨ Fonctionnalités principales

| Module | Description |
|---|---|
| 📦 Ressources | Ajouter, modifier, supprimer et afficher les ressources |
| 👥 Bénéficiaires | Gérer les informations des bénéficiaires |
| 📋 Demandes | Enregistrer et traiter les demandes avec une file FIFO |
| 🚚 Distributions | Suivre les distributions avec une pile LIFO |
| 🔄 Échanges | Gérer les échanges de ressources |
| 🚨 Alertes | Détecter les anomalies et les situations critiques |
| 📊 Statistiques | Consulter les statistiques et l'historique |

## 🧠 Structures de données utilisées

- Listes chaînées : gestion dynamique des données.
- Files FIFO : traitement des demandes dans l'ordre d'arrivée.
- Piles LIFO : suivi des distributions.
- Arbres binaires : organisation et recherche des données.

## 🛠️ Technologies utilisées

- Langage C
- GCC Compiler
- Structures de données
- Fichiers TXT pour la persistance des données

## 📁 Structure du projet

text
PROJETC/
│
├── dataa/
│   ├── main.c
│   ├── gestion.h
│   ├── commun.c
│   ├── ressources.c
│   ├── beneficiaires.c
│   ├── demandes.c
│   ├── distributions.c
│   ├── echange.c
│   ├── alerte.c
│   ├── statistiques.c
│   └── Fichiers TXT
│
└── README.md

## ⚙️ Installation et exécution

### 1. Cloner le projet

git clone URL_DU_REPOSITORY

### 2. Accéder au dossier

cd PROJETC/dataa

### 3. Compiler le projet

gcc main.c commun.c ressources.c beneficiaires.c demandes.c distributions.c echange.c alerte.c statistiques.c -o PROJETC.exe

### 4. Exécuter le programme

./PROJETC.exe

## ❤️ Meet Our Team

<div align="center">

<img src="sticker.png" width="120" alt="The Click Team">

### 🚀 The Click – Turning Ideas into Impact!

One team, one vision, endless possibilities.

Designed with ❤️ by The Click Team

</div>.
