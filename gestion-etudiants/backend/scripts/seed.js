require('dotenv').config();
const mongoose = require('mongoose');
const { seedDatabase } = require('../src/utils/seedData');

const runSeed = async () => {
  try {
    // Connexion à MongoDB
    await mongoose.connect(process.env.MONGODB_URI, {
      useNewUrlParser: true,
      useUnifiedTopology: true,
    });
    console.log('Connecté à MongoDB');

    // Lancer le seeding
    await seedDatabase();
    console.log('Seeding terminé avec succès !');

    // Fermer la connexion
    await mongoose.connection.close();
    console.log('Connexion fermée');
    process.exit(0);
  } catch (error) {
    console.error('Erreur lors du seeding:', error);
    process.exit(1);
  }
};

runSeed();