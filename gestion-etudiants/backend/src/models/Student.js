const mongoose = require('mongoose');

const adresseSchema = new mongoose.Schema({
  rue: {
    type: String,
    trim: true
  },
  ville: {
    type: String,
    trim: true
  },
  codePostal: {
    type: String,
    trim: true,
    match: [/^\d{5}$/, 'Le code postal doit contenir 5 chiffres']
  },
  pays: {
    type: String,
    default: 'France',
    trim: true
  }
});

const studentSchema = new mongoose.Schema({
  nom: {
    type: String,
    required: [true, 'Le nom est requis'],
    trim: true,
    minlength: [2, 'Le nom doit contenir au moins 2 caractères'],
    maxlength: [50, 'Le nom ne peut pas dépasser 50 caractères'],
    match: [/^[a-zA-ZÀ-ÿ\s-']+$/, 'Le nom ne peut contenir que des lettres, espaces, tirets et apostrophes']
  },
  prenom: {
    type: String,
    required: [true, 'Le prénom est requis'],
    trim: true,
    minlength: [2, 'Le prénom doit contenir au moins 2 caractères'],
    maxlength: [50, 'Le prénom ne peut pas dépasser 50 caractères'],
    match: [/^[a-zA-ZÀ-ÿ\s-']+$/, 'Le prénom ne peut contenir que des lettres, espaces, tirets et apostrophes']
  },
  email: {
    type: String,
    required: [true, 'L\'email est requis'],
    unique: true,
    trim: true,
    lowercase: true,
    match: [/^\w+([.-]?\w+)*@\w+([.-]?\w+)*(\.\w{2,3})+$/, 'Format d\'email invalide']
  },
  age: {
    type: Number,
    required: [true, 'L\'âge est requis'],
    min: [16, 'L\'âge minimum est de 16 ans'],
    max: [100, 'L\'âge maximum est de 100 ans']
  },
  classe: {
    type: String,
    required: [true, 'La classe est requise'],
    trim: true
  },
  telephone: {
    type: String,
    trim: true,
    match: [/^\+33[1-9](\d{8})$/, 'Format de téléphone invalide (ex: +33123456789)']
  },
  adresse: adresseSchema,
  dateInscription: {
    type: Date,
    default: Date.now
  },
  statut: {
    type: String,
    enum: ['actif', 'inactif', 'diplômé'],
    default: 'actif'
  }
}, {
  timestamps: true
});

// Index pour améliorer les performances de recherche
studentSchema.index({ email: 1 });
studentSchema.index({ nom: 1, prenom: 1 });
studentSchema.index({ classe: 1 });

// Méthode virtuelle pour le nom complet
studentSchema.virtual('nomComplet').get(function() {
  return `${this.prenom} ${this.nom}`;
});

// Assurer que les virtuels sont inclus dans JSON
studentSchema.set('toJSON', { virtuals: true });

module.exports = mongoose.model('Student', studentSchema);