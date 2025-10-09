import React from 'react';
import { Link, useLocation } from 'react-router-dom';

const Header = () => {
  const location = useLocation();

  const isActive = (path) => {
    return location.pathname === path ? 'nav-link active' : 'nav-link';
  };

  return (
    <header className="header">
      <div className="container">
        <div className="header-content">
          <Link to="/" className="logo">
            🎓 Gestion d'Étudiants
          </Link>
          <nav className="nav">
            <Link to="/" className={isActive('/')}>
              Accueil
            </Link>
            <Link to="/etudiants" className={isActive('/etudiants')}>
              Liste des Étudiants
            </Link>
            <Link to="/etudiants/nouveau" className={isActive('/etudiants/nouveau')}>
              Ajouter un Étudiant
            </Link>
          </nav>
        </div>
      </div>
    </header>
  );
};

export default Header;