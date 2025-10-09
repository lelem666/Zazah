const Student = require('../models/Student');

const sampleStudents = [
  {
    nom: 'Dupont',
    prenom: 'Jean',
    email: 'jean.dupont@email.com',
    age: 20,
    classe: 'L3 Informatique',
    telephone: '+33123456789',
    adresse: {
      rue: '123 Rue de la Paix',
      ville: 'Paris',
      codePostal: '75001',
      pays: 'France'
    },
    statut: 'actif'
  },
  {
    nom: 'Martin',
    prenom: 'Marie',
    email: 'marie.martin@email.com',
    age: 19,
    classe: 'L2 Mathématiques',
    telephone: '+33987654321',
    adresse: {
      rue: '456 Avenue des Champs',
      ville: 'Lyon',
      codePostal: '69000',
      pays: 'France'
    },
    statut: 'actif'
  },
  {
    nom: 'Bernard',
    prenom: 'Pierre',
    email: 'pierre.bernard@email.com',
    age: 22,
    classe: 'M1 Informatique',
    telephone: '+33555123456',
    adresse: {
      rue: '789 Boulevard Saint-Michel',
      ville: 'Marseille',
      codePostal: '13000',
      pays: 'France'
    },
    statut: 'actif'
  },
  {
    nom: 'Durand',
    prenom: 'Sophie',
    email: 'sophie.durand@email.com',
    age: 21,
    classe: 'L3 Physique',
    telephone: '+33444987654',
    adresse: {
      rue: '321 Rue de la République',
      ville: 'Toulouse',
      codePostal: '31000',
      pays: 'France'
    },
    statut: 'inactif'
  },
  {
    nom: 'Moreau',
    prenom: 'Antoine',
    email: 'antoine.moreau@email.com',
    age: 23,
    classe: 'M2 Informatique',
    telephone: '+33333555777',
    adresse: {
      rue: '654 Place de la Comédie',
      ville: 'Montpellier',
      codePostal: '34000',
      pays: 'France'
    },
    statut: 'diplômé'
  },
  {
    nom: 'Petit',
    prenom: 'Camille',
    email: 'camille.petit@email.com',
    age: 18,
    classe: 'L1 Biologie',
    telephone: '+33222444666',
    adresse: {
      rue: '987 Cours Mirabeau',
      ville: 'Aix-en-Provence',
      codePostal: '13100',
      pays: 'France'
    },
    statut: 'actif'
  },
  {
    nom: 'Roux',
    prenom: 'Thomas',
    email: 'thomas.roux@email.com',
    age: 20,
    classe: 'L3 Informatique',
    telephone: '+33111333555',
    adresse: {
      rue: '147 Rue Nationale',
      ville: 'Lille',
      codePostal: '59000',
      pays: 'France'
    },
    statut: 'actif'
  },
  {
    nom: 'Fournier',
    prenom: 'Emma',
    email: 'emma.fournier@email.com',
    age: 19,
    classe: 'L2 Chimie',
    telephone: '+33666888999',
    adresse: {
      rue: '258 Avenue de la Liberté',
      ville: 'Strasbourg',
      codePostal: '67000',
      pays: 'France'
    },
    statut: 'actif'
  }
];

const seedDatabase = async () => {
  try {
    // Supprimer tous les étudiants existants
    await Student.deleteMany({});
    console.log('Base de données nettoyée');

    // Insérer les données d'exemple
    const createdStudents = await Student.insertMany(sampleStudents);
    console.log(`${createdStudents.length} étudiants créés avec succès`);

    return createdStudents;
  } catch (error) {
    console.error('Erreur lors du seeding:', error);
    throw error;
  }
};

module.exports = { seedDatabase, sampleStudents };