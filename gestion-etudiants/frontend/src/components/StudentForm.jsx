import React, { useState, useEffect } from 'react';
import { useNavigate } from 'react-router-dom';
import studentService from '../services/studentService';

const StudentForm = ({ studentId = null, onSubmit }) => {
  const navigate = useNavigate();
  const isEditing = Boolean(studentId);

  const [formData, setFormData] = useState({
    nom: '',
    prenom: '',
    email: '',
    age: '',
    classe: '',
    telephone: '',
    adresse: {
      rue: '',
      ville: '',
      codePostal: '',
      pays: 'France'
    },
    statut: 'actif'
  });

  const [errors, setErrors] = useState({});
  const [loading, setLoading] = useState(false);
  const [message, setMessage] = useState('');

  // Charger les données de l'étudiant si on est en mode édition
  useEffect(() => {
    if (isEditing) {
      loadStudent();
    }
  }, [studentId]);

  const loadStudent = async () => {
    try {
      setLoading(true);
      const response = await studentService.getStudentById(studentId);
      const student = response.data;
      
      setFormData({
        nom: student.nom || '',
        prenom: student.prenom || '',
        email: student.email || '',
        age: student.age || '',
        classe: student.classe || '',
        telephone: student.telephone || '',
        adresse: {
          rue: student.adresse?.rue || '',
          ville: student.adresse?.ville || '',
          codePostal: student.adresse?.codePostal || '',
          pays: student.adresse?.pays || 'France'
        },
        statut: student.statut || 'actif'
      });
    } catch (error) {
      setMessage(error.message || 'Erreur lors du chargement de l\'étudiant');
    } finally {
      setLoading(false);
    }
  };

  const handleChange = (e) => {
    const { name, value } = e.target;
    
    if (name.startsWith('adresse.')) {
      const field = name.split('.')[1];
      setFormData(prev => ({
        ...prev,
        adresse: {
          ...prev.adresse,
          [field]: value
        }
      }));
    } else {
      setFormData(prev => ({
        ...prev,
        [name]: value
      }));
    }

    // Effacer l'erreur du champ modifié
    if (errors[name]) {
      setErrors(prev => ({
        ...prev,
        [name]: ''
      }));
    }
  };

  const validateForm = () => {
    const newErrors = {};

    // Validation nom
    if (!formData.nom.trim()) {
      newErrors.nom = 'Le nom est requis';
    } else if (formData.nom.length < 2) {
      newErrors.nom = 'Le nom doit contenir au moins 2 caractères';
    } else if (!/^[a-zA-ZÀ-ÿ\s-']+$/.test(formData.nom)) {
      newErrors.nom = 'Le nom ne peut contenir que des lettres, espaces, tirets et apostrophes';
    }

    // Validation prénom
    if (!formData.prenom.trim()) {
      newErrors.prenom = 'Le prénom est requis';
    } else if (formData.prenom.length < 2) {
      newErrors.prenom = 'Le prénom doit contenir au moins 2 caractères';
    } else if (!/^[a-zA-ZÀ-ÿ\s-']+$/.test(formData.prenom)) {
      newErrors.prenom = 'Le prénom ne peut contenir que des lettres, espaces, tirets et apostrophes';
    }

    // Validation email
    if (!formData.email.trim()) {
      newErrors.email = 'L\'email est requis';
    } else if (!/^\w+([.-]?\w+)*@\w+([.-]?\w+)*(\.\w{2,3})+$/.test(formData.email)) {
      newErrors.email = 'Format d\'email invalide';
    }

    // Validation âge
    if (!formData.age) {
      newErrors.age = 'L\'âge est requis';
    } else if (formData.age < 16 || formData.age > 100) {
      newErrors.age = 'L\'âge doit être entre 16 et 100 ans';
    }

    // Validation classe
    if (!formData.classe.trim()) {
      newErrors.classe = 'La classe est requise';
    }

    // Validation téléphone (optionnel)
    if (formData.telephone && !/^\+33[1-9](\d{8})$/.test(formData.telephone)) {
      newErrors.telephone = 'Format de téléphone invalide (ex: +33123456789)';
    }

    // Validation code postal (optionnel)
    if (formData.adresse.codePostal && !/^\d{5}$/.test(formData.adresse.codePostal)) {
      newErrors['adresse.codePostal'] = 'Le code postal doit contenir 5 chiffres';
    }

    setErrors(newErrors);
    return Object.keys(newErrors).length === 0;
  };

  const handleSubmit = async (e) => {
    e.preventDefault();
    
    if (!validateForm()) {
      return;
    }

    try {
      setLoading(true);
      setMessage('');

      // Nettoyer les données avant envoi
      const cleanData = {
        ...formData,
        age: parseInt(formData.age),
        telephone: formData.telephone || undefined,
        adresse: {
          ...formData.adresse,
          rue: formData.adresse.rue || undefined,
          ville: formData.adresse.ville || undefined,
          codePostal: formData.adresse.codePostal || undefined
        }
      };

      let response;
      if (isEditing) {
        response = await studentService.updateStudent(studentId, cleanData);
        setMessage('Étudiant modifié avec succès !');
      } else {
        response = await studentService.createStudent(cleanData);
        setMessage('Étudiant créé avec succès !');
      }

      if (onSubmit) {
        onSubmit(response.data);
      }

      // Rediriger après un délai
      setTimeout(() => {
        navigate('/etudiants');
      }, 1500);

    } catch (error) {
      if (error.errors) {
        // Erreurs de validation du serveur
        const serverErrors = {};
        error.errors.forEach(err => {
          serverErrors[err.field] = err.message;
        });
        setErrors(serverErrors);
      } else {
        setMessage(error.message || 'Une erreur est survenue');
      }
    } finally {
      setLoading(false);
    }
  };

  if (loading && isEditing && !formData.nom) {
    return (
      <div className="loading">
        <div className="spinner"></div>
      </div>
    );
  }

  return (
    <div className="card">
      <div className="card-header">
        <h2 className="card-title">
          {isEditing ? 'Modifier l\'étudiant' : 'Ajouter un nouvel étudiant'}
        </h2>
      </div>
      <div className="card-content">
        {message && (
          <div className={`message ${message.includes('succès') ? 'message-success' : 'message-error'}`}>
            {message}
          </div>
        )}

        <form onSubmit={handleSubmit}>
          <div className="form-row">
            <div className="form-group">
              <label htmlFor="nom" className="form-label required">Nom</label>
              <input
                type="text"
                id="nom"
                name="nom"
                value={formData.nom}
                onChange={handleChange}
                className={`form-input ${errors.nom ? 'error' : ''}`}
                placeholder="Dupont"
              />
              {errors.nom && <div className="form-error">{errors.nom}</div>}
            </div>

            <div className="form-group">
              <label htmlFor="prenom" className="form-label required">Prénom</label>
              <input
                type="text"
                id="prenom"
                name="prenom"
                value={formData.prenom}
                onChange={handleChange}
                className={`form-input ${errors.prenom ? 'error' : ''}`}
                placeholder="Jean"
              />
              {errors.prenom && <div className="form-error">{errors.prenom}</div>}
            </div>
          </div>

          <div className="form-row">
            <div className="form-group">
              <label htmlFor="email" className="form-label required">Email</label>
              <input
                type="email"
                id="email"
                name="email"
                value={formData.email}
                onChange={handleChange}
                className={`form-input ${errors.email ? 'error' : ''}`}
                placeholder="jean.dupont@email.com"
              />
              {errors.email && <div className="form-error">{errors.email}</div>}
            </div>

            <div className="form-group">
              <label htmlFor="age" className="form-label required">Âge</label>
              <input
                type="number"
                id="age"
                name="age"
                value={formData.age}
                onChange={handleChange}
                className={`form-input ${errors.age ? 'error' : ''}`}
                min="16"
                max="100"
                placeholder="20"
              />
              {errors.age && <div className="form-error">{errors.age}</div>}
            </div>
          </div>

          <div className="form-row">
            <div className="form-group">
              <label htmlFor="classe" className="form-label required">Classe</label>
              <input
                type="text"
                id="classe"
                name="classe"
                value={formData.classe}
                onChange={handleChange}
                className={`form-input ${errors.classe ? 'error' : ''}`}
                placeholder="L3 Informatique"
              />
              {errors.classe && <div className="form-error">{errors.classe}</div>}
            </div>

            <div className="form-group">
              <label htmlFor="telephone" className="form-label">Téléphone</label>
              <input
                type="tel"
                id="telephone"
                name="telephone"
                value={formData.telephone}
                onChange={handleChange}
                className={`form-input ${errors.telephone ? 'error' : ''}`}
                placeholder="+33123456789"
              />
              {errors.telephone && <div className="form-error">{errors.telephone}</div>}
            </div>
          </div>

          <div className="form-group">
            <label htmlFor="statut" className="form-label">Statut</label>
            <select
              id="statut"
              name="statut"
              value={formData.statut}
              onChange={handleChange}
              className="form-select"
            >
              <option value="actif">Actif</option>
              <option value="inactif">Inactif</option>
              <option value="diplômé">Diplômé</option>
            </select>
          </div>

          <h3 style={{ marginTop: '2rem', marginBottom: '1rem', color: '#374151' }}>Adresse (optionnel)</h3>

          <div className="form-group">
            <label htmlFor="adresse.rue" className="form-label">Rue</label>
            <input
              type="text"
              id="adresse.rue"
              name="adresse.rue"
              value={formData.adresse.rue}
              onChange={handleChange}
              className="form-input"
              placeholder="123 Rue de la Paix"
            />
          </div>

          <div className="form-row">
            <div className="form-group">
              <label htmlFor="adresse.ville" className="form-label">Ville</label>
              <input
                type="text"
                id="adresse.ville"
                name="adresse.ville"
                value={formData.adresse.ville}
                onChange={handleChange}
                className="form-input"
                placeholder="Paris"
              />
            </div>

            <div className="form-group">
              <label htmlFor="adresse.codePostal" className="form-label">Code Postal</label>
              <input
                type="text"
                id="adresse.codePostal"
                name="adresse.codePostal"
                value={formData.adresse.codePostal}
                onChange={handleChange}
                className={`form-input ${errors['adresse.codePostal'] ? 'error' : ''}`}
                placeholder="75001"
              />
              {errors['adresse.codePostal'] && <div className="form-error">{errors['adresse.codePostal']}</div>}
            </div>
          </div>

          <div className="form-group">
            <label htmlFor="adresse.pays" className="form-label">Pays</label>
            <input
              type="text"
              id="adresse.pays"
              name="adresse.pays"
              value={formData.adresse.pays}
              onChange={handleChange}
              className="form-input"
              placeholder="France"
            />
          </div>

          <div className="flex justify-between gap-4" style={{ marginTop: '2rem' }}>
            <button
              type="button"
              onClick={() => navigate('/etudiants')}
              className="btn btn-secondary"
              disabled={loading}
            >
              Annuler
            </button>
            <button
              type="submit"
              className="btn btn-primary"
              disabled={loading}
            >
              {loading ? 'En cours...' : (isEditing ? 'Modifier' : 'Créer')}
            </button>
          </div>
        </form>
      </div>
    </div>
  );
};

export default StudentForm;