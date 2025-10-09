# 🚀 Guide de Démarrage Rapide

Ce guide vous permettra de démarrer rapidement l'application de gestion d'étudiants.

## ⚡ Démarrage Express (Recommandé)

### 1. Prérequis
Assurez-vous d'avoir installé :
- Node.js (version 18+)
- MongoDB (version 6+)

### 2. Démarrer MongoDB
```bash
# Sur Ubuntu/Debian
sudo systemctl start mongod

# Sur macOS avec Homebrew
brew services start mongodb-community

# Avec Docker
docker run -d -p 27017:27017 --name mongodb mongo:latest
```

### 3. Installation des Dépendances
```bash
# Backend
cd backend
npm install

# Frontend
cd ../frontend
npm install
```

### 4. Démarrage Automatique
```bash
# Depuis la racine du projet
./start-dev.sh
```

Le script démarre automatiquement le backend et le frontend !

## 🔧 Démarrage Manuel

### Backend (Terminal 1)
```bash
cd backend
npm run dev
```
Serveur disponible sur : http://localhost:3000

### Frontend (Terminal 2)
```bash
cd frontend
npm run dev
```
Application disponible sur : http://localhost:5173

## 📊 Données d'Exemple

Pour ajouter des données d'exemple :
```bash
cd backend
npm run seed
```

## 🧪 Test de l'API

### Vérifier la Santé de l'API
```bash
curl http://localhost:3000/health
```

### Tester les Endpoints
```bash
# Récupérer tous les étudiants
curl http://localhost:3000/api/etudiants

# Récupérer les statistiques
curl http://localhost:3000/api/etudiants/stats

# Créer un étudiant
curl -X POST http://localhost:3000/api/etudiants \
  -H "Content-Type: application/json" \
  -d '{
    "nom": "Test",
    "prenom": "Utilisateur",
    "email": "test@email.com",
    "age": 20,
    "classe": "Test Class"
  }'
```

## 🌐 Accès à l'Application

Une fois démarrée, l'application est accessible à :
- **Frontend** : http://localhost:5173
- **API Backend** : http://localhost:3000
- **Health Check** : http://localhost:3000/health

## 📱 Fonctionnalités Disponibles

1. **Page d'Accueil** - Vue d'ensemble et statistiques
2. **Liste des Étudiants** - Affichage, recherche et filtrage
3. **Ajouter un Étudiant** - Formulaire de création
4. **Modifier un Étudiant** - Formulaire d'édition
5. **Supprimer un Étudiant** - Avec confirmation

## 🔍 Dépannage Rapide

### MongoDB ne démarre pas
```bash
# Vérifier le statut
sudo systemctl status mongod

# Redémarrer
sudo systemctl restart mongod
```

### Port déjà utilisé
```bash
# Trouver le processus
lsof -ti:3000
# Tuer le processus
kill -9 <PID>
```

### Erreur de connexion à la base
- Vérifiez que MongoDB est démarré
- Vérifiez l'URL dans le fichier `.env`

## 📞 Support

Si vous rencontrez des problèmes :
1. Consultez les logs dans les terminaux
2. Vérifiez que tous les services sont démarrés
3. Consultez le README.md pour plus de détails

---

**Bon développement ! 🎓**