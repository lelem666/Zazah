# 🎓 Système de Gestion d'Étudiants

Une application web moderne et complète pour la gestion des étudiants, développée avec React, Express.js et MongoDB.

## 📋 Table des Matières

- [Aperçu](#aperçu)
- [Fonctionnalités](#fonctionnalités)
- [Technologies](#technologies)
- [Installation](#installation)
- [Utilisation](#utilisation)
- [API Documentation](#api-documentation)
- [Structure du Projet](#structure-du-projet)
- [Contribution](#contribution)

## 🎯 Aperçu

Ce projet est un système complet de gestion d'étudiants qui permet de :
- Créer, lire, modifier et supprimer des profils d'étudiants
- Rechercher et filtrer les étudiants
- Visualiser des statistiques en temps réel
- Gérer les informations personnelles et académiques

## ✨ Fonctionnalités

### 🔧 Fonctionnalités Principales
- **CRUD Complet** : Gestion complète des étudiants
- **Recherche Avancée** : Recherche par nom, prénom ou email
- **Filtrage** : Filtres par classe et statut
- **Pagination** : Navigation efficace dans les listes
- **Validation** : Validation côté client et serveur
- **Responsive Design** : Interface adaptée à tous les écrans

### 📊 Tableau de Bord
- Statistiques en temps réel
- Répartition par classe
- Compteurs par statut (actif, inactif, diplômé)

### 🎨 Interface Utilisateur
- Design moderne et intuitif
- Messages de confirmation et d'erreur
- Loading states et animations
- Navigation breadcrumb

## 🛠️ Technologies

### Frontend
- **React 18** - Bibliothèque UI moderne
- **Vite** - Build tool rapide
- **React Router** - Navigation côté client
- **Axios** - Client HTTP
- **CSS3** - Styling moderne et responsive

### Backend
- **Node.js** - Runtime JavaScript
- **Express.js** - Framework web
- **MongoDB** - Base de données NoSQL
- **Mongoose** - ODM pour MongoDB
- **Joi** - Validation des données

### Outils
- **CORS** - Gestion des requêtes cross-origin
- **Morgan** - Logging HTTP
- **Helmet** - Sécurité HTTP
- **Nodemon** - Rechargement automatique

## 🚀 Installation

### Prérequis
- Node.js (version 18+)
- MongoDB (version 6+)
- Git

### 1. Cloner le Projet
```bash
git clone <url-du-repo>
cd gestion-etudiants
```

### 2. Installation du Backend
```bash
cd backend
npm install
```

### 3. Configuration de l'Environnement
Créer un fichier `.env` dans le dossier `backend` :
```env
MONGODB_URI=mongodb://localhost:27017/ecole
PORT=3000
NODE_ENV=development
CORS_ORIGIN=http://localhost:5173
```

### 4. Installation du Frontend
```bash
cd ../frontend
npm install
```

### 5. Démarrage de MongoDB
```bash
# Sur Ubuntu/Debian
sudo systemctl start mongod

# Sur macOS avec Homebrew
brew services start mongodb-community

# Ou avec Docker
docker run -d -p 27017:27017 --name mongodb mongo:latest
```

## 🎮 Utilisation

### Démarrage en Mode Développement

#### Terminal 1 - Backend
```bash
cd backend
npm run dev
```
Le serveur démarre sur `http://localhost:3000`

#### Terminal 2 - Frontend
```bash
cd frontend
npm run dev
```
L'application démarre sur `http://localhost:5173`

### Démarrage en Mode Production

#### Backend
```bash
cd backend
npm start
```

#### Frontend
```bash
cd frontend
npm run build
npm run preview
```

## 📚 API Documentation

### Base URL
```
http://localhost:3000/api
```

### Endpoints

#### Étudiants

| Méthode | Endpoint | Description |
|---------|----------|-------------|
| GET | `/etudiants` | Liste tous les étudiants |
| GET | `/etudiants/:id` | Récupère un étudiant |
| POST | `/etudiants` | Crée un étudiant |
| PUT | `/etudiants/:id` | Modifie un étudiant |
| DELETE | `/etudiants/:id` | Supprime un étudiant |
| GET | `/etudiants/stats` | Statistiques |

#### Paramètres de Requête (GET /etudiants)
- `page` : Numéro de page (défaut: 1)
- `limit` : Nombre d'éléments par page (défaut: 10)
- `search` : Terme de recherche
- `classe` : Filtrer par classe
- `statut` : Filtrer par statut

#### Exemple de Données Étudiant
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
  },
  "statut": "actif"
}
```

## 📁 Structure du Projet

```
gestion-etudiants/
├── backend/                    # API Express.js
│   ├── src/
│   │   ├── controllers/        # Logique métier
│   │   ├── models/            # Modèles Mongoose
│   │   ├── routes/            # Routes API
│   │   ├── middleware/        # Middleware personnalisé
│   │   ├── config/            # Configuration
│   │   └── app.js             # Configuration Express
│   ├── server.js              # Point d'entrée
│   ├── package.json
│   └── .env
│
├── frontend/                   # Application React
│   ├── src/
│   │   ├── components/        # Composants réutilisables
│   │   ├── pages/            # Pages principales
│   │   ├── services/         # Services API
│   │   ├── styles/           # Fichiers CSS
│   │   ├── App.jsx           # Composant principal
│   │   └── main.jsx          # Point d'entrée
│   ├── public/
│   ├── package.json
│   └── vite.config.js
│
├── README.md
└── cahier_des_charges_gestion_etudiants.md
```

## 🧪 Tests

### Tests Backend (à venir)
```bash
cd backend
npm test
```

### Tests Frontend (à venir)
```bash
cd frontend
npm test
```

## 🔧 Scripts Disponibles

### Backend
- `npm start` : Démarrage en production
- `npm run dev` : Démarrage en développement avec nodemon
- `npm test` : Lancement des tests

### Frontend
- `npm run dev` : Démarrage du serveur de développement
- `npm run build` : Build de production
- `npm run preview` : Prévisualisation du build
- `npm run lint` : Vérification du code

## 🐛 Dépannage

### Problèmes Courants

#### MongoDB ne se connecte pas
```bash
# Vérifier que MongoDB est démarré
sudo systemctl status mongod

# Vérifier la connexion
mongo --eval "db.runCommand('ping')"
```

#### Port déjà utilisé
```bash
# Trouver le processus utilisant le port
lsof -ti:3000
kill -9 <PID>
```

#### Erreurs de CORS
Vérifier la variable `CORS_ORIGIN` dans le fichier `.env`

## 🤝 Contribution

1. Fork le projet
2. Créer une branche feature (`git checkout -b feature/AmazingFeature`)
3. Commit les changements (`git commit -m 'Add some AmazingFeature'`)
4. Push vers la branche (`git push origin feature/AmazingFeature`)
5. Ouvrir une Pull Request

## 📄 Licence

Ce projet est sous licence MIT. Voir le fichier `LICENSE` pour plus de détails.

## 👥 Auteurs

- **Votre Nom** - *Développement initial* - [VotreGitHub](https://github.com/votre-username)

## 🙏 Remerciements

- React Team pour l'excellente documentation
- Express.js pour le framework backend
- MongoDB pour la base de données
- Vite pour l'outil de build rapide

---

**Note** : Ce projet a été développé dans un cadre pédagogique pour apprendre le développement Full-Stack avec React, Express.js et MongoDB.