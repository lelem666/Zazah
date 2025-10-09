# Cahier des Charges - Système de Gestion d'Étudiants

## 📋 Informations Générales

**Projet :** Système de Gestion d'Étudiants  
**Technologies :** ReactJS (Vite) + ExpressJS + MongoDB  
**Type :** Application Web Full-Stack  
**Date :** Octobre 2025  

---

## 🎯 Objectifs du Projet

### Objectif Principal
Développer une application web complète permettant la gestion des étudiants d'une école avec les fonctionnalités CRUD (Create, Read, Update, Delete).

### Objectifs Spécifiques
- Créer une interface utilisateur moderne et responsive avec React
- Développer une API REST robuste avec Express.js
- Implémenter une base de données MongoDB pour la persistance
- Assurer la communication entre le frontend et le backend
- Respecter les bonnes pratiques de développement web

---

## 🏗️ Architecture Technique

### Stack Technologique

#### Frontend
- **Framework :** React 18+ avec Vite
- **Langage :** JavaScript/TypeScript
- **Styling :** CSS3 / Styled-components / Tailwind CSS
- **Gestion d'état :** React Hooks (useState, useEffect)
- **HTTP Client :** Axios ou Fetch API

#### Backend
- **Runtime :** Node.js
- **Framework :** Express.js
- **Middleware :** CORS, Body-parser, Morgan
- **Validation :** Joi ou Express-validator

#### Base de Données
- **SGBD :** MongoDB
- **ODM :** Mongoose
- **Base de données :** `ecole`
- **Collection :** `etudiants`

### Architecture Générale
```
┌─────────────────┐    HTTP/REST    ┌─────────────────┐    MongoDB    ┌─────────────────┐
│   Frontend      │ ◄──────────────► │   Backend       │ ◄────────────► │   Database      │
│   React + Vite  │                 │   Express.js    │               │   MongoDB       │
│   Port: 5173    │                 │   Port: 3000    │               │   Port: 27017   │
└─────────────────┘                 └─────────────────┘               └─────────────────┘
```

---

## 📊 Spécifications Fonctionnelles

### Fonctionnalités Principales

#### 1. Gestion des Étudiants
- **Ajouter un étudiant** : Formulaire de création avec validation
- **Lister les étudiants** : Affichage de tous les étudiants avec pagination
- **Modifier un étudiant** : Édition des informations existantes
- **Supprimer un étudiant** : Suppression avec confirmation

#### 2. Interface Utilisateur
- **Page d'accueil** : Vue d'ensemble avec statistiques
- **Formulaire d'ajout** : Interface de création d'étudiant
- **Liste des étudiants** : Tableau avec actions (modifier/supprimer)
- **Formulaire de modification** : Interface d'édition pré-remplie

---

## 🗃️ Modèle de Données

### Structure de l'Étudiant

```javascript
{
  _id: ObjectId,
  nom: String (requis, 2-50 caractères),
  prenom: String (requis, 2-50 caractères),
  email: String (requis, format email, unique),
  age: Number (requis, 16-100),
  classe: String (requis),
  telephone: String (optionnel, format international),
  adresse: {
    rue: String,
    ville: String,
    codePostal: String,
    pays: String (défaut: "France")
  },
  dateInscription: Date (défaut: Date.now),
  statut: String (enum: ["actif", "inactif", "diplômé"], défaut: "actif"),
  createdAt: Date,
  updatedAt: Date
}
```

### Contraintes de Validation
- **Nom/Prénom** : Lettres uniquement, première lettre majuscule
- **Email** : Format valide et unique dans la collection
- **Âge** : Nombre entier entre 16 et 100
- **Téléphone** : Format international (+33...)
- **Code postal** : 5 chiffres pour la France

---

## 🔌 API REST - Endpoints

### Base URL
`http://localhost:3000/api`

### Endpoints Étudiants

| Méthode | Endpoint | Description | Corps de requête |
|---------|----------|-------------|------------------|
| GET | `/etudiants` | Récupérer tous les étudiants | - |
| GET | `/etudiants/:id` | Récupérer un étudiant par ID | - |
| POST | `/etudiants` | Créer un nouvel étudiant | Objet étudiant |
| PUT | `/etudiants/:id` | Modifier un étudiant | Objet étudiant |
| DELETE | `/etudiants/:id` | Supprimer un étudiant | - |

### Exemples de Requêtes

#### Créer un étudiant (POST)
```json
{
  "nom": "Dupont",
  "prenom": "Jean",
  "email": "jean.dupont@email.com",
  "age": 20,
  "classe": "L3 Informatique",
  "telephone": "+33123456789",
  "adresse": {
    "rue": "123 Rue de la Paix",
    "ville": "Paris",
    "codePostal": "75001",
    "pays": "France"
  }
}
```

#### Réponse Success (201)
```json
{
  "success": true,
  "message": "Étudiant créé avec succès",
  "data": {
    "_id": "64f8a1b2c3d4e5f6a7b8c9d0",
    "nom": "Dupont",
    "prenom": "Jean",
    // ... autres champs
    "createdAt": "2025-10-09T10:30:00.000Z"
  }
}
```

### Codes de Réponse HTTP
- **200** : Succès (GET, PUT)
- **201** : Créé avec succès (POST)
- **204** : Supprimé avec succès (DELETE)
- **400** : Erreur de validation
- **404** : Ressource non trouvée
- **500** : Erreur serveur

---

## 🎨 Spécifications Interface Utilisateur

### Pages et Composants

#### 1. Page d'Accueil (`/`)
- **Header** : Titre de l'application + navigation
- **Statistiques** : Nombre total d'étudiants, par classe, par statut
- **Actions rapides** : Boutons vers ajout/liste d'étudiants

#### 2. Liste des Étudiants (`/etudiants`)
- **Tableau responsive** avec colonnes :
  - Nom complet
  - Email
  - Âge
  - Classe
  - Statut
  - Actions (Modifier/Supprimer)
- **Pagination** : 10 étudiants par page
- **Recherche** : Filtrage par nom/email
- **Bouton d'ajout** : Redirection vers formulaire

#### 3. Formulaire d'Ajout (`/etudiants/nouveau`)
- **Champs requis** : Nom, Prénom, Email, Âge, Classe
- **Champs optionnels** : Téléphone, Adresse complète
- **Validation temps réel** : Messages d'erreur sous chaque champ
- **Boutons** : Enregistrer / Annuler

#### 4. Formulaire de Modification (`/etudiants/:id/modifier`)
- **Formulaire pré-rempli** avec données existantes
- **Même validation** que le formulaire d'ajout
- **Boutons** : Mettre à jour / Annuler

### Design System

#### Couleurs
- **Primaire** : #3B82F6 (Bleu)
- **Secondaire** : #10B981 (Vert)
- **Danger** : #EF4444 (Rouge)
- **Warning** : #F59E0B (Orange)
- **Neutre** : #6B7280 (Gris)

#### Typographie
- **Titre principal** : 2rem, font-weight: 700
- **Sous-titres** : 1.5rem, font-weight: 600
- **Corps de texte** : 1rem, font-weight: 400
- **Police** : Inter, system-ui, sans-serif

#### Composants UI
- **Boutons** : Arrondis (8px), padding (12px 24px)
- **Inputs** : Border radius (6px), focus outline bleu
- **Cards** : Shadow subtile, border radius (12px)
- **Modals** : Overlay semi-transparent, animation fade

---

## 📁 Structure du Projet

```
gestion-etudiants/
├── frontend/                    # Application React
│   ├── public/
│   │   ├── index.html
│   │   └── favicon.ico
│   ├── src/
│   │   ├── components/          # Composants réutilisables
│   │   │   ├── Header.jsx
│   │   │   ├── StudentCard.jsx
│   │   │   ├── StudentForm.jsx
│   │   │   └── StudentTable.jsx
│   │   ├── pages/              # Pages principales
│   │   │   ├── Home.jsx
│   │   │   ├── StudentList.jsx
│   │   │   ├── AddStudent.jsx
│   │   │   └── EditStudent.jsx
│   │   ├── services/           # Appels API
│   │   │   └── studentService.js
│   │   ├── utils/              # Fonctions utilitaires
│   │   │   └── validation.js
│   │   ├── styles/             # Fichiers CSS
│   │   │   └── global.css
│   │   ├── App.jsx             # Composant principal
│   │   └── main.jsx            # Point d'entrée
│   ├── package.json
│   └── vite.config.js
│
├── backend/                     # API Express
│   ├── src/
│   │   ├── controllers/         # Logique métier
│   │   │   └── studentController.js
│   │   ├── models/             # Modèles Mongoose
│   │   │   └── Student.js
│   │   ├── routes/             # Routes API
│   │   │   └── studentRoutes.js
│   │   ├── middleware/         # Middleware personnalisé
│   │   │   ├── errorHandler.js
│   │   │   └── validation.js
│   │   ├── config/             # Configuration
│   │   │   └── database.js
│   │   └── app.js              # Configuration Express
│   ├── server.js               # Point d'entrée serveur
│   └── package.json
│
├── docs/                       # Documentation
│   ├── api-documentation.md
│   └── user-guide.md
│
├── README.md                   # Guide d'installation
└── .gitignore                  # Fichiers à ignorer
```

---

## ⚙️ Configuration et Installation

### Prérequis
- **Node.js** : Version 18+
- **MongoDB** : Version 6+
- **Git** : Pour le versioning
- **IDE** : VS Code recommandé

### Installation Backend

```bash
# Créer le dossier backend
mkdir backend && cd backend

# Initialiser le projet Node.js
npm init -y

# Installer les dépendances
npm install express mongoose cors dotenv morgan helmet
npm install -D nodemon concurrently

# Variables d'environnement (.env)
MONGODB_URI=mongodb://localhost:27017/ecole
PORT=3000
NODE_ENV=development
```

### Installation Frontend

```bash
# Créer l'application React avec Vite
npm create vite@latest frontend -- --template react
cd frontend

# Installer les dépendances
npm install axios react-router-dom

# Dépendances de développement
npm install -D tailwindcss postcss autoprefixer
```

### Base de Données MongoDB

```javascript
// Configuration de connexion
const mongoose = require('mongoose');

const connectDB = async () => {
  try {
    await mongoose.connect(process.env.MONGODB_URI);
    console.log('MongoDB connecté avec succès');
  } catch (error) {
    console.error('Erreur de connexion MongoDB:', error);
    process.exit(1);
  }
};
```

---

## 🧪 Tests et Validation

### Tests Backend
- **Tests unitaires** : Jest + Supertest
- **Tests d'intégration** : Routes API
- **Tests de validation** : Schémas Mongoose

### Tests Frontend
- **Tests composants** : React Testing Library
- **Tests d'intégration** : Cypress (E2E)
- **Tests de validation** : Formulaires

### Critères d'Acceptation
- ✅ Tous les endpoints API fonctionnels
- ✅ Interface utilisateur responsive
- ✅ Validation des données côté client et serveur
- ✅ Gestion d'erreurs appropriée
- ✅ Performance acceptable (< 2s chargement)

---

## 📈 Livrables

### Livrables Techniques
1. **Code source complet** (Frontend + Backend)
2. **Base de données** avec données de test
3. **Documentation API** (Postman/Swagger)
4. **Guide d'installation** et déploiement

### Livrables Fonctionnels
1. **Application déployée** et fonctionnelle
2. **Démonstration vidéo** des fonctionnalités
3. **Manuel utilisateur** simplifié
4. **Rapport de tests** et validation

---

## 🚀 Évolutions Futures

### Fonctionnalités Avancées
- **Authentification** : Login/Register des administrateurs
- **Recherche avancée** : Filtres multiples et tri
- **Export de données** : CSV/PDF des listes d'étudiants
- **Notifications** : Alertes pour les actions importantes
- **Dashboard analytics** : Graphiques et statistiques

### Améliorations Techniques
- **TypeScript** : Migration pour une meilleure robustesse
- **Tests automatisés** : CI/CD avec GitHub Actions
- **Déploiement cloud** : Heroku/Vercel/AWS
- **Cache Redis** : Optimisation des performances
- **API versioning** : Gestion des versions d'API

---

## 📞 Support et Maintenance

### Documentation
- **README détaillé** avec instructions d'installation
- **Documentation API** avec exemples
- **Guide de contribution** pour les développeurs
- **Changelog** des versions

### Maintenance
- **Mises à jour sécurité** : Dépendances npm
- **Monitoring** : Logs d'erreurs et performances
- **Sauvegarde** : Base de données régulière
- **Support utilisateur** : FAQ et guide de dépannage

---

*Ce cahier des charges constitue la base technique et fonctionnelle pour le développement du système de gestion d'étudiants. Il doit être validé avant le début du développement et peut être amendé selon les besoins spécifiques du projet.*