import React from 'react';
import { Link, useParams } from 'react-router-dom';
import StudentForm from '../components/StudentForm';

const EditStudent = () => {
  const { id } = useParams();

  return (
    <div className="container">
      <div className="main">
        {/* Breadcrumb */}
        <div className="breadcrumb">
          <Link to="/" className="breadcrumb-link">Accueil</Link>
          <span className="breadcrumb-separator">›</span>
          <Link to="/etudiants" className="breadcrumb-link">Étudiants</Link>
          <span className="breadcrumb-separator">›</span>
          <span className="breadcrumb-current">Modifier</span>
        </div>

        {/* En-tête */}
        <div className="mb-4">
          <h1 style={{ fontSize: '2rem', fontWeight: '700', color: '#111827', margin: 0 }}>
            Modifier l'Étudiant
          </h1>
          <p style={{ color: '#6b7280', margin: '0.5rem 0 0 0' }}>
            Modifiez les informations de l'étudiant dans le formulaire ci-dessous
          </p>
        </div>

        {/* Formulaire */}
        <StudentForm studentId={id} />

        <style jsx>{`
          .breadcrumb {
            display: flex;
            align-items: center;
            gap: 0.5rem;
            margin-bottom: 2rem;
            font-size: 0.875rem;
          }

          .breadcrumb-link {
            color: #3b82f6;
            text-decoration: none;
            transition: color 0.2s;
          }

          .breadcrumb-link:hover {
            color: #2563eb;
            text-decoration: underline;
          }

          .breadcrumb-separator {
            color: #9ca3af;
          }

          .breadcrumb-current {
            color: #6b7280;
            font-weight: 500;
          }
        `}</style>
      </div>
    </div>
  );
};

export default EditStudent;