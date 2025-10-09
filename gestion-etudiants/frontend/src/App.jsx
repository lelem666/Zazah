import React from 'react';
import { Routes, Route } from 'react-router-dom';
import Header from './components/Header';
import Home from './pages/Home';
import StudentList from './pages/StudentList';
import AddStudent from './pages/AddStudent';
import EditStudent from './pages/EditStudent';

function App() {
  return (
    <div className="App">
      <Header />
      <Routes>
        <Route path="/" element={<Home />} />
        <Route path="/etudiants" element={<StudentList />} />
        <Route path="/etudiants/nouveau" element={<AddStudent />} />
        <Route path="/etudiants/:id/modifier" element={<EditStudent />} />
        <Route path="*" element={<NotFound />} />
      </Routes>
    </div>
  );
}

// Composant pour les pages non trouvées
const NotFound = () => {
  return (
    <div className="container">
      <div className="main">
        <div className="card">
          <div className="card-content text-center">
            <div style={{ fontSize: '4rem', marginBottom: '1rem' }}>🔍</div>
            <h1 style={{ fontSize: '2rem', fontWeight: '700', color: '#111827', marginBottom: '1rem' }}>
              Page non trouvée
            </h1>
            <p style={{ color: '#6b7280', marginBottom: '2rem' }}>
              La page que vous recherchez n'existe pas ou a été déplacée.
            </p>
            <div className="flex gap-2 justify-center">
              <a href="/" className="btn btn-primary">
                Retour à l'accueil
              </a>
              <a href="/etudiants" className="btn btn-secondary">
                Liste des étudiants
              </a>
            </div>
          </div>
        </div>
      </div>
    </div>
  );
};

export default App;