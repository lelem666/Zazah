import React, { useState, useEffect } from 'react';

const SearchBar = ({ onSearch, onFilter }) => {
  const [searchTerm, setSearchTerm] = useState('');
  const [classe, setClasse] = useState('');
  const [statut, setStatut] = useState('');

  // Debounce pour la recherche
  useEffect(() => {
    const timer = setTimeout(() => {
      if (onSearch) {
        onSearch(searchTerm);
      }
    }, 300);

    return () => clearTimeout(timer);
  }, [searchTerm, onSearch]);

  // Appliquer les filtres
  useEffect(() => {
    if (onFilter) {
      onFilter({ classe, statut });
    }
  }, [classe, statut, onFilter]);

  const handleReset = () => {
    setSearchTerm('');
    setClasse('');
    setStatut('');
  };

  return (
    <div className="card">
      <div className="card-header">
        <h3 className="card-title">Recherche et Filtres</h3>
      </div>
      <div className="card-content">
        <div className="search-container">
          <div className="form-group search-input">
            <label htmlFor="search" className="form-label">Rechercher</label>
            <input
              type="text"
              id="search"
              value={searchTerm}
              onChange={(e) => setSearchTerm(e.target.value)}
              className="form-input"
              placeholder="Nom, prénom ou email..."
            />
          </div>

          <div className="form-group">
            <label htmlFor="classe-filter" className="form-label">Classe</label>
            <input
              type="text"
              id="classe-filter"
              value={classe}
              onChange={(e) => setClasse(e.target.value)}
              className="form-input"
              placeholder="Filtrer par classe..."
            />
          </div>

          <div className="form-group">
            <label htmlFor="statut-filter" className="form-label">Statut</label>
            <select
              id="statut-filter"
              value={statut}
              onChange={(e) => setStatut(e.target.value)}
              className="form-select"
            >
              <option value="">Tous les statuts</option>
              <option value="actif">Actif</option>
              <option value="inactif">Inactif</option>
              <option value="diplômé">Diplômé</option>
            </select>
          </div>

          <div className="form-group" style={{ display: 'flex', alignItems: 'end' }}>
            <button
              onClick={handleReset}
              className="btn btn-secondary"
              title="Réinitialiser les filtres"
            >
              🔄 Reset
            </button>
          </div>
        </div>
      </div>
    </div>
  );
};

export default SearchBar;