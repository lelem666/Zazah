#!/bin/bash

# Script de démarrage pour le développement
# Ce script démarre le backend et le frontend en parallèle

echo "🚀 Démarrage du système de gestion d'étudiants..."

# Vérifier si MongoDB est en cours d'exécution
if ! pgrep -x "mongod" > /dev/null; then
    echo "⚠️  MongoDB ne semble pas être en cours d'exécution"
    echo "   Veuillez démarrer MongoDB avec: sudo systemctl start mongod"
    echo "   Ou avec Docker: docker run -d -p 27017:27017 --name mongodb mongo:latest"
    exit 1
fi

echo "✅ MongoDB détecté"

# Fonction pour nettoyer les processus en arrière-plan
cleanup() {
    echo "🛑 Arrêt des serveurs..."
    kill $BACKEND_PID $FRONTEND_PID 2>/dev/null
    exit
}

# Capturer Ctrl+C pour nettoyer
trap cleanup SIGINT

# Démarrer le backend
echo "🔧 Démarrage du backend..."
cd backend
npm run dev &
BACKEND_PID=$!

# Attendre que le backend soit prêt
sleep 3

# Démarrer le frontend
echo "🎨 Démarrage du frontend..."
cd ../frontend
npm run dev &
FRONTEND_PID=$!

echo ""
echo "🎉 Serveurs démarrés !"
echo "   Backend:  http://localhost:3000"
echo "   Frontend: http://localhost:5173"
echo ""
echo "Appuyez sur Ctrl+C pour arrêter les serveurs"

# Attendre que les processus se terminent
wait