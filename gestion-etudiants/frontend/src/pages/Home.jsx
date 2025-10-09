import React, { useState, useEffect } from 'react';
import { Link } from 'react-router-dom';
import StatsCards from '../components/StatsCards';
import studentService from '../services/studentService';

const Home = () => {
  const [stats, setStats] = useState(null);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState('');

  useEffect(() => {
    loadStats();
  }, []);

  const loadStats = async () => {
    try {
      setLoading(true);
      const response = await studentService.getStats();
      setStats(response.data);
    } catch (error) {
      setError(error.message || 'Erreur lors du chargement des statistiques');
    } finally {
      setLoading(false);
    }
  };

  return (
    <div className="container">
      <div className="main">
        {/* En-tête de la page */}
        <div className="text-center mb-4">
          <h1 style={{ fontSize: '2.5rem', fontWeight: '700', color: '#111827', marginBottom: '1rem' }}>
            🎓 Système de Gestion d'Étudiants
          </h1>
          <p style={{ fontSize: '1.1rem', color: '#6b7280', maxWidth: '600px', margin: '0 auto' }}>
            Gérez facilement les informations de vos étudiants avec notre interface moderne et intuitive.
          </p>
        </div>

        {/* Message d'erreur */}
        {error && (
          <div className="message message-error">
            {error}
          </div>
        )}

        {/* Cartes de statistiques */}
        <StatsCards stats={stats} loading={loading} />

        {/* Actions rapides */}
        <div className="card" style={{ marginTop: '2rem' }}>
          <div className="card-header">
            <h2 className="card-title">Actions Rapides</h2>
          </div>
          <div className="card-content">
            <div className="quick-actions">
              <Link to="/etudiants/nouveau" className="action-card">
                <div className="action-icon">➕</div>
                <div className="action-content">
                  <h3>Ajouter un Étudiant</h3>
                  <p>Créer un nouveau profil d'étudiant avec toutes les informations nécessaires</p>
                </div>
              </Link>

              <Link to="/etudiants" className="action-card">
                <div className="action-icon">📋</div>
                <div className="action-content">
                  <h3>Liste des Étudiants</h3>
                  <p>Consulter, rechercher et gérer tous les étudiants enregistrés</p>
                </div>
              </Link>

              <div className="action-card" onClick={loadStats} style={{ cursor: 'pointer' }}>
                <div className="action-icon">📊</div>
                <div className="action-content">
                  <h3>Actualiser les Statistiques</h3>
                  <p>Mettre à jour les données et statistiques en temps réel</p>
                </div>
              </div>
            </div>
          </div>
        </div>

        {/* Informations sur l'application */}
        <div className="card" style={{ marginTop: '2rem' }}>
          <div className="card-header">
            <h2 className="card-title">À propos de l'Application</h2>
          </div>
          <div className="card-content">
            <div className="about-grid">
              <div className="about-item">
                <h4>🚀 Technologies Utilisées</h4>
                <ul>
                  <li>Frontend: React 18 + Vite</li>
                  <li>Backend: Node.js + Express.js</li>
                  <li>Base de données: MongoDB</li>
                  <li>Styling: CSS3 moderne</li>
                </ul>
              </div>

              <div className="about-item">
                <h4>✨ Fonctionnalités</h4>
                <ul>
                  <li>Gestion CRUD complète des étudiants</li>
                  <li>Recherche et filtrage avancés</li>
                  <li>Interface responsive et moderne</li>
                  <li>Validation des données en temps réel</li>
                </ul>
              </div>

              <div className="about-item">
                <h4>🎯 Objectifs Pédagogiques</h4>
                <ul>
                  <li>Apprentissage du développement Full-Stack</li>
                  <li>Maîtrise des API REST</li>
                  <li>Gestion des bases de données NoSQL</li>
                  <li>Bonnes pratiques de développement</li>
                </ul>
              </div>
            </div>
          </div>
        </div>
      </div>

      <style jsx>{`
        .quick-actions {
          display: grid;
          grid-template-columns: repeat(auto-fit, minmax(300px, 1fr));
          gap: 1.5rem;
        }

        .action-card {
          display: flex;
          align-items: center;
          gap: 1rem;
          padding: 1.5rem;
          background: #f9fafb;
          border: 2px solid #e5e7eb;
          border-radius: 12px;
          text-decoration: none;
          color: inherit;
          transition: all 0.2s;
        }

        .action-card:hover {
          border-color: #3b82f6;
          background: #eff6ff;
          transform: translateY(-2px);
          box-shadow: 0 4px 12px rgba(59, 130, 246, 0.15);
        }

        .action-icon {
          font-size: 2.5rem;
          flex-shrink: 0;
        }

        .action-content h3 {
          margin: 0 0 0.5rem 0;
          font-size: 1.1rem;
          font-weight: 600;
          color: #111827;
        }

        .action-content p {
          margin: 0;
          font-size: 0.875rem;
          color: #6b7280;
          line-height: 1.4;
        }

        .about-grid {
          display: grid;
          grid-template-columns: repeat(auto-fit, minmax(250px, 1fr));
          gap: 2rem;
        }

        .about-item h4 {
          margin: 0 0 1rem 0;
          font-size: 1.1rem;
          font-weight: 600;
          color: #111827;
        }

        .about-item ul {
          margin: 0;
          padding-left: 1.5rem;
        }

        .about-item li {
          margin-bottom: 0.5rem;
          color: #6b7280;
          line-height: 1.4;
        }

        @media (max-width: 768px) {
          .quick-actions {
            grid-template-columns: 1fr;
          }
          
          .action-card {
            flex-direction: column;
            text-align: center;
          }
          
          .about-grid {
            grid-template-columns: 1fr;
          }
        }
      `}</style>
    </div>
  );
};

export default Home;