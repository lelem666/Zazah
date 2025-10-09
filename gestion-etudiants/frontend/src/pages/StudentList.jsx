import React, { useState, useEffect, useCallback } from 'react';
import { Link } from 'react-router-dom';
import StudentTable from '../components/StudentTable';
import SearchBar from '../components/SearchBar';
import Pagination from '../components/Pagination';
import studentService from '../services/studentService';

const StudentList = () => {
  const [students, setStudents] = useState([]);
  const [pagination, setPagination] = useState({
    currentPage: 1,
    totalPages: 1,
    totalStudents: 0,
    hasNext: false,
    hasPrev: false
  });
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState('');
  const [message, setMessage] = useState('');
  
  // Paramètres de recherche et filtrage
  const [searchParams, setSearchParams] = useState({
    search: '',
    classe: '',
    statut: '',
    page: 1,
    limit: 10
  });

  // Charger les étudiants
  const loadStudents = useCallback(async () => {
    try {
      setLoading(true);
      setError('');
      
      const response = await studentService.getAllStudents(searchParams);
      setStudents(response.data);
      setPagination(response.pagination);
    } catch (error) {
      setError(error.message || 'Erreur lors du chargement des étudiants');
      setStudents([]);
    } finally {
      setLoading(false);
    }
  }, [searchParams]);

  // Charger les étudiants au montage et quand les paramètres changent
  useEffect(() => {
    loadStudents();
  }, [loadStudents]);

  // Gérer la recherche
  const handleSearch = useCallback((searchTerm) => {
    setSearchParams(prev => ({
      ...prev,
      search: searchTerm,
      page: 1 // Remettre à la première page
    }));
  }, []);

  // Gérer les filtres
  const handleFilter = useCallback((filters) => {
    setSearchParams(prev => ({
      ...prev,
      classe: filters.classe,
      statut: filters.statut,
      page: 1 // Remettre à la première page
    }));
  }, []);

  // Gérer le changement de page
  const handlePageChange = useCallback((page) => {
    setSearchParams(prev => ({
      ...prev,
      page
    }));
  }, []);

  // Supprimer un étudiant
  const handleDeleteStudent = async (studentId) => {
    try {
      await studentService.deleteStudent(studentId);
      setMessage('Étudiant supprimé avec succès');
      
      // Recharger les étudiants
      await loadStudents();
      
      // Effacer le message après 3 secondes
      setTimeout(() => setMessage(''), 3000);
    } catch (error) {
      setError(error.message || 'Erreur lors de la suppression');
      setTimeout(() => setError(''), 5000);
    }
  };

  return (
    <div className="container">
      <div className="main">
        {/* En-tête */}
        <div className="flex justify-between items-center mb-4">
          <div>
            <h1 style={{ fontSize: '2rem', fontWeight: '700', color: '#111827', margin: 0 }}>
              Liste des Étudiants
            </h1>
            <p style={{ color: '#6b7280', margin: '0.5rem 0 0 0' }}>
              Gérez et consultez tous les étudiants enregistrés
            </p>
          </div>
          <Link to="/etudiants/nouveau" className="btn btn-primary">
            ➕ Ajouter un Étudiant
          </Link>
        </div>

        {/* Messages */}
        {message && (
          <div className="message message-success">
            {message}
          </div>
        )}

        {error && (
          <div className="message message-error">
            {error}
          </div>
        )}

        {/* Barre de recherche et filtres */}
        <SearchBar 
          onSearch={handleSearch}
          onFilter={handleFilter}
        />

        {/* Résumé des résultats */}
        {!loading && (
          <div style={{ 
            margin: '1rem 0', 
            padding: '1rem', 
            background: '#f9fafb', 
            borderRadius: '8px',
            display: 'flex',
            justifyContent: 'space-between',
            alignItems: 'center',
            flexWrap: 'wrap',
            gap: '1rem'
          }}>
            <div>
              <strong>{pagination.totalStudents}</strong> étudiant{pagination.totalStudents > 1 ? 's' : ''} trouvé{pagination.totalStudents > 1 ? 's' : ''}
              {searchParams.search && (
                <span> pour "<em>{searchParams.search}</em>"</span>
              )}
              {(searchParams.classe || searchParams.statut) && (
                <span> avec les filtres appliqués</span>
              )}
            </div>
            
            {(searchParams.search || searchParams.classe || searchParams.statut) && (
              <button
                onClick={() => {
                  setSearchParams({
                    search: '',
                    classe: '',
                    statut: '',
                    page: 1,
                    limit: 10
                  });
                }}
                className="btn btn-sm btn-secondary"
              >
                Effacer les filtres
              </button>
            )}
          </div>
        )}

        {/* Tableau des étudiants */}
        <StudentTable
          students={students}
          onDelete={handleDeleteStudent}
          loading={loading}
        />

        {/* Pagination */}
        {!loading && students.length > 0 && (
          <Pagination
            currentPage={pagination.currentPage}
            totalPages={pagination.totalPages}
            totalStudents={pagination.totalStudents}
            onPageChange={handlePageChange}
          />
        )}

        {/* Message si aucun résultat */}
        {!loading && students.length === 0 && !error && (
          <div className="card">
            <div className="card-content text-center">
              <div style={{ fontSize: '3rem', marginBottom: '1rem' }}>🔍</div>
              <h3 style={{ marginBottom: '1rem', color: '#374151' }}>
                Aucun étudiant trouvé
              </h3>
              <p style={{ color: '#6b7280', marginBottom: '2rem' }}>
                {searchParams.search || searchParams.classe || searchParams.statut
                  ? 'Essayez de modifier vos critères de recherche ou filtres.'
                  : 'Commencez par ajouter votre premier étudiant.'}
              </p>
              <div className="flex gap-2 justify-center">
                {(searchParams.search || searchParams.classe || searchParams.statut) && (
                  <button
                    onClick={() => {
                      setSearchParams({
                        search: '',
                        classe: '',
                        statut: '',
                        page: 1,
                        limit: 10
                      });
                    }}
                    className="btn btn-secondary"
                  >
                    Effacer les filtres
                  </button>
                )}
                <Link to="/etudiants/nouveau" className="btn btn-primary">
                  Ajouter un étudiant
                </Link>
              </div>
            </div>
          </div>
        )}
      </div>
    </div>
  );
};

export default StudentList;