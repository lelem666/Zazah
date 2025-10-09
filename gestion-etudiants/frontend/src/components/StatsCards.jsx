import React from 'react';

const StatsCards = ({ stats, loading }) => {
  if (loading) {
    return (
      <div className="stats-grid">
        {[1, 2, 3, 4].map((i) => (
          <div key={i} className="stat-card">
            <div className="loading">
              <div className="spinner"></div>
            </div>
          </div>
        ))}
      </div>
    );
  }

  if (!stats) {
    return null;
  }

  const statsData = [
    {
      label: 'Total Étudiants',
      value: stats.total || 0,
      icon: '👥',
      color: '#3b82f6'
    },
    {
      label: 'Étudiants Actifs',
      value: stats.actifs || 0,
      icon: '✅',
      color: '#10b981'
    },
    {
      label: 'Étudiants Inactifs',
      value: stats.inactifs || 0,
      icon: '⏸️',
      color: '#f59e0b'
    },
    {
      label: 'Diplômés',
      value: stats.diplomes || 0,
      icon: '🎓',
      color: '#8b5cf6'
    }
  ];

  return (
    <div className="stats-grid">
      {statsData.map((stat, index) => (
        <div key={index} className="stat-card">
          <div className="stat-icon" style={{ fontSize: '2rem', marginBottom: '0.5rem' }}>
            {stat.icon}
          </div>
          <div className="stat-number" style={{ color: stat.color }}>
            {stat.value}
          </div>
          <div className="stat-label">
            {stat.label}
          </div>
        </div>
      ))}

      {/* Affichage des statistiques par classe si disponibles */}
      {stats.parClasse && stats.parClasse.length > 0 && (
        <div className="card" style={{ gridColumn: '1 / -1', marginTop: '1rem' }}>
          <div className="card-header">
            <h3 className="card-title">Répartition par Classe</h3>
          </div>
          <div className="card-content">
            <div className="classe-stats">
              {stats.parClasse.slice(0, 5).map((classe, index) => (
                <div key={index} className="classe-item">
                  <div className="classe-name">{classe._id || 'Non définie'}</div>
                  <div className="classe-count">
                    <span className="count-number">{classe.count}</span>
                    <span className="count-label">étudiant{classe.count > 1 ? 's' : ''}</span>
                  </div>
                </div>
              ))}
              {stats.parClasse.length > 5 && (
                <div className="classe-item">
                  <div className="classe-name">Autres classes</div>
                  <div className="classe-count">
                    <span className="count-number">
                      {stats.parClasse.slice(5).reduce((sum, classe) => sum + classe.count, 0)}
                    </span>
                    <span className="count-label">étudiants</span>
                  </div>
                </div>
              )}
            </div>
          </div>
        </div>
      )}

      <style jsx>{`
        .classe-stats {
          display: grid;
          gap: 0.75rem;
        }

        .classe-item {
          display: flex;
          justify-content: space-between;
          align-items: center;
          padding: 0.75rem;
          background: #f9fafb;
          border-radius: 8px;
          border-left: 4px solid #3b82f6;
        }

        .classe-name {
          font-weight: 500;
          color: #374151;
        }

        .classe-count {
          display: flex;
          align-items: center;
          gap: 0.25rem;
        }

        .count-number {
          font-weight: 700;
          color: #3b82f6;
          font-size: 1.1rem;
        }

        .count-label {
          font-size: 0.875rem;
          color: #6b7280;
        }

        @media (max-width: 768px) {
          .classe-item {
            flex-direction: column;
            align-items: flex-start;
            gap: 0.5rem;
          }
        }
      `}</style>
    </div>
  );
};

export default StatsCards;