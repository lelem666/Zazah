import axios from 'axios';

// Configuration de base d'axios
const api = axios.create({
  baseURL: '/api',
  headers: {
    'Content-Type': 'application/json',
  },
});

// Intercepteur pour gérer les erreurs globalement
api.interceptors.response.use(
  (response) => response,
  (error) => {
    console.error('Erreur API:', error.response?.data || error.message);
    return Promise.reject(error);
  }
);

const studentService = {
  // Récupérer tous les étudiants avec pagination et filtres
  getAllStudents: async (params = {}) => {
    try {
      const response = await api.get('/etudiants', { params });
      return response.data;
    } catch (error) {
      throw error.response?.data || { message: 'Erreur lors de la récupération des étudiants' };
    }
  },

  // Récupérer un étudiant par ID
  getStudentById: async (id) => {
    try {
      const response = await api.get(`/etudiants/${id}`);
      return response.data;
    } catch (error) {
      throw error.response?.data || { message: 'Erreur lors de la récupération de l\'étudiant' };
    }
  },

  // Créer un nouvel étudiant
  createStudent: async (studentData) => {
    try {
      const response = await api.post('/etudiants', studentData);
      return response.data;
    } catch (error) {
      throw error.response?.data || { message: 'Erreur lors de la création de l\'étudiant' };
    }
  },

  // Modifier un étudiant
  updateStudent: async (id, studentData) => {
    try {
      const response = await api.put(`/etudiants/${id}`, studentData);
      return response.data;
    } catch (error) {
      throw error.response?.data || { message: 'Erreur lors de la modification de l\'étudiant' };
    }
  },

  // Supprimer un étudiant
  deleteStudent: async (id) => {
    try {
      const response = await api.delete(`/etudiants/${id}`);
      return response.data;
    } catch (error) {
      throw error.response?.data || { message: 'Erreur lors de la suppression de l\'étudiant' };
    }
  },

  // Récupérer les statistiques
  getStats: async () => {
    try {
      const response = await api.get('/etudiants/stats');
      return response.data;
    } catch (error) {
      throw error.response?.data || { message: 'Erreur lors de la récupération des statistiques' };
    }
  }
};

export default studentService;