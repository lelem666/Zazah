import React, { useState } from 'react';
import { Link } from 'react-router-dom';

const StudentTable = ({ students, onDelete, loading }) => {
  const [deleteConfirm, setDeleteConfirm] = useState(null);

  const handleDeleteClick = (student) => {
    setDeleteConfirm(student);
  };

  const handleConfirmDelete = async () => {
    if (deleteConfirm && onDelete) {
      await onDelete(deleteConfirm._id);
      setDeleteConfirm(null);
    }
  };

  const handleCancelDelete = () => {
    setDeleteConfirm(null);
  };

  const getStatusBadge = (statut) => {
    const statusClasses = {
      'actif': 'badge-success',
      'inactif': 'badge-warning',
      'diplômé': 'badge-info'
    };

    return (
      <span className={`badge ${statusClasses[statut] || 'badge-secondary'}`}>
        {statut}
      </span>
    );
  };

  const formatDate = (dateString) => {
    return new Date(dateString).toLocaleDateString('fr-FR');
  };

  if (loading) {
    return (
      <div className="loading">
        <div className="spinner"></div>
      </div>
    );
  }

  if (!students || students.length === 0) {
    return (
      <div className="card">
        <div className="card-content text-center">
          <p style={{ color: '#6b7280', fontSize: '1.1rem', margin: '2rem 0' }}>
            Aucun étudiant trouvé
          </p>
          <Link to="/etudiants/nouveau" className="btn btn-primary">
            Ajouter le premier étudiant
          </Link>
        </div>
      </div>
    );
  }

  return (
    <>
      <div className="card">
        <div className="table-container">
          <table className="table">
            <thead>
              <tr>
                <th>Nom complet</th>
                <th>Email</th>
                <th>Âge</th>
                <th>Classe</th>
                <th>Statut</th>
                <th>Date d'inscription</th>
                <th>Actions</th>
              </tr>
            </thead>
            <tbody>
              {students.map((student) => (
                <tr key={student._id}>
                  <td>
                    <div>
                      <div style={{ fontWeight: '500' }}>
                        {student.prenom} {student.nom}
                      </div>
                      {student.telephone && (
                        <div style={{ fontSize: '0.875rem', color: '#6b7280' }}>
                          {student.telephone}
                        </div>
                      )}
                    </div>
                  </td>
                  <td>{student.email}</td>
                  <td>{student.age} ans</td>
                  <td>{student.classe}</td>
                  <td>{getStatusBadge(student.statut)}</td>
                  <td>{formatDate(student.dateInscription)}</td>
                  <td>
                    <div className="table-actions">
                      <Link
                        to={`/etudiants/${student._id}/modifier`}
                        className="btn btn-sm btn-secondary"
                        title="Modifier"
                      >
                        ✏️ Modifier
                      </Link>
                      <button
                        onClick={() => handleDeleteClick(student)}
                        className="btn btn-sm btn-danger"
                        title="Supprimer"
                      >
                        🗑️ Supprimer
                      </button>
                    </div>
                  </td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      </div>

      {/* Modal de confirmation de suppression */}
      {deleteConfirm && (
        <div className="modal-overlay">
          <div className="modal">
            <div className="modal-header">
              <h3 className="modal-title">Confirmer la suppression</h3>
              <button
                onClick={handleCancelDelete}
                className="modal-close"
                aria-label="Fermer"
              >
                ×
              </button>
            </div>
            <div className="modal-content">
              <p>
                Êtes-vous sûr de vouloir supprimer l'étudiant{' '}
                <strong>{deleteConfirm.prenom} {deleteConfirm.nom}</strong> ?
              </p>
              <p style={{ color: '#ef4444', fontSize: '0.875rem', marginTop: '0.5rem' }}>
                Cette action est irréversible.
              </p>
            </div>
            <div className="modal-footer">
              <button
                onClick={handleCancelDelete}
                className="btn btn-secondary"
              >
                Annuler
              </button>
              <button
                onClick={handleConfirmDelete}
                className="btn btn-danger"
              >
                Supprimer
              </button>
            </div>
          </div>
        </div>
      )}

      <style jsx>{`
        .badge {
          padding: 0.25rem 0.5rem;
          border-radius: 0.375rem;
          font-size: 0.75rem;
          font-weight: 500;
          text-transform: uppercase;
        }
        
        .badge-success {
          background-color: #d1fae5;
          color: #065f46;
        }
        
        .badge-warning {
          background-color: #fef3c7;
          color: #92400e;
        }
        
        .badge-info {
          background-color: #dbeafe;
          color: #1e40af;
        }
        
        .badge-secondary {
          background-color: #f3f4f6;
          color: #374151;
        }
      `}</style>
    </>
  );
};

export default StudentTable;