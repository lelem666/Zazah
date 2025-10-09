const Student = require('../models/Student');
const Joi = require('joi');

// Schéma de validation Joi
const studentValidationSchema = Joi.object({
  nom: Joi.string().min(2).max(50).pattern(/^[a-zA-ZÀ-ÿ\s-']+$/).required()
    .messages({
      'string.pattern.base': 'Le nom ne peut contenir que des lettres, espaces, tirets et apostrophes',
      'string.min': 'Le nom doit contenir au moins 2 caractères',
      'string.max': 'Le nom ne peut pas dépasser 50 caractères',
      'any.required': 'Le nom est requis'
    }),
  prenom: Joi.string().min(2).max(50).pattern(/^[a-zA-ZÀ-ÿ\s-']+$/).required()
    .messages({
      'string.pattern.base': 'Le prénom ne peut contenir que des lettres, espaces, tirets et apostrophes',
      'string.min': 'Le prénom doit contenir au moins 2 caractères',
      'string.max': 'Le prénom ne peut pas dépasser 50 caractères',
      'any.required': 'Le prénom est requis'
    }),
  email: Joi.string().email().required()
    .messages({
      'string.email': 'Format d\'email invalide',
      'any.required': 'L\'email est requis'
    }),
  age: Joi.number().integer().min(16).max(100).required()
    .messages({
      'number.min': 'L\'âge minimum est de 16 ans',
      'number.max': 'L\'âge maximum est de 100 ans',
      'any.required': 'L\'âge est requis'
    }),
  classe: Joi.string().required()
    .messages({
      'any.required': 'La classe est requise'
    }),
  telephone: Joi.string().pattern(/^\+33[1-9](\d{8})$/).optional()
    .messages({
      'string.pattern.base': 'Format de téléphone invalide (ex: +33123456789)'
    }),
  adresse: Joi.object({
    rue: Joi.string().optional(),
    ville: Joi.string().optional(),
    codePostal: Joi.string().pattern(/^\d{5}$/).optional()
      .messages({
        'string.pattern.base': 'Le code postal doit contenir 5 chiffres'
      }),
    pays: Joi.string().default('France').optional()
  }).optional(),
  statut: Joi.string().valid('actif', 'inactif', 'diplômé').default('actif').optional()
});

// @desc    Récupérer tous les étudiants
// @route   GET /api/etudiants
// @access  Public
const getAllStudents = async (req, res) => {
  try {
    const { page = 1, limit = 10, search = '', classe = '', statut = '' } = req.query;
    
    // Construire le filtre de recherche
    let filter = {};
    
    if (search) {
      filter.$or = [
        { nom: { $regex: search, $options: 'i' } },
        { prenom: { $regex: search, $options: 'i' } },
        { email: { $regex: search, $options: 'i' } }
      ];
    }
    
    if (classe) {
      filter.classe = { $regex: classe, $options: 'i' };
    }
    
    if (statut) {
      filter.statut = statut;
    }

    const students = await Student.find(filter)
      .limit(limit * 1)
      .skip((page - 1) * limit)
      .sort({ createdAt: -1 });

    const total = await Student.countDocuments(filter);

    res.json({
      success: true,
      data: students,
      pagination: {
        currentPage: parseInt(page),
        totalPages: Math.ceil(total / limit),
        totalStudents: total,
        hasNext: page < Math.ceil(total / limit),
        hasPrev: page > 1
      }
    });
  } catch (error) {
    res.status(500).json({
      success: false,
      message: 'Erreur lors de la récupération des étudiants',
      error: error.message
    });
  }
};

// @desc    Récupérer un étudiant par ID
// @route   GET /api/etudiants/:id
// @access  Public
const getStudentById = async (req, res) => {
  try {
    const student = await Student.findById(req.params.id);

    if (!student) {
      return res.status(404).json({
        success: false,
        message: 'Étudiant non trouvé'
      });
    }

    res.json({
      success: true,
      data: student
    });
  } catch (error) {
    if (error.name === 'CastError') {
      return res.status(400).json({
        success: false,
        message: 'ID d\'étudiant invalide'
      });
    }

    res.status(500).json({
      success: false,
      message: 'Erreur lors de la récupération de l\'étudiant',
      error: error.message
    });
  }
};

// @desc    Créer un nouvel étudiant
// @route   POST /api/etudiants
// @access  Public
const createStudent = async (req, res) => {
  try {
    // Validation des données
    const { error, value } = studentValidationSchema.validate(req.body);
    
    if (error) {
      return res.status(400).json({
        success: false,
        message: 'Données invalides',
        errors: error.details.map(detail => ({
          field: detail.path[0],
          message: detail.message
        }))
      });
    }

    // Vérifier si l'email existe déjà
    const existingStudent = await Student.findOne({ email: value.email });
    if (existingStudent) {
      return res.status(400).json({
        success: false,
        message: 'Un étudiant avec cet email existe déjà'
      });
    }

    const student = await Student.create(value);

    res.status(201).json({
      success: true,
      message: 'Étudiant créé avec succès',
      data: student
    });
  } catch (error) {
    if (error.code === 11000) {
      return res.status(400).json({
        success: false,
        message: 'Un étudiant avec cet email existe déjà'
      });
    }

    res.status(500).json({
      success: false,
      message: 'Erreur lors de la création de l\'étudiant',
      error: error.message
    });
  }
};

// @desc    Modifier un étudiant
// @route   PUT /api/etudiants/:id
// @access  Public
const updateStudent = async (req, res) => {
  try {
    // Validation des données
    const { error, value } = studentValidationSchema.validate(req.body);
    
    if (error) {
      return res.status(400).json({
        success: false,
        message: 'Données invalides',
        errors: error.details.map(detail => ({
          field: detail.path[0],
          message: detail.message
        }))
      });
    }

    // Vérifier si l'étudiant existe
    let student = await Student.findById(req.params.id);
    if (!student) {
      return res.status(404).json({
        success: false,
        message: 'Étudiant non trouvé'
      });
    }

    // Vérifier si l'email est déjà utilisé par un autre étudiant
    if (value.email !== student.email) {
      const existingStudent = await Student.findOne({ 
        email: value.email, 
        _id: { $ne: req.params.id } 
      });
      if (existingStudent) {
        return res.status(400).json({
          success: false,
          message: 'Un autre étudiant utilise déjà cet email'
        });
      }
    }

    student = await Student.findByIdAndUpdate(
      req.params.id,
      value,
      { new: true, runValidators: true }
    );

    res.json({
      success: true,
      message: 'Étudiant modifié avec succès',
      data: student
    });
  } catch (error) {
    if (error.name === 'CastError') {
      return res.status(400).json({
        success: false,
        message: 'ID d\'étudiant invalide'
      });
    }

    if (error.code === 11000) {
      return res.status(400).json({
        success: false,
        message: 'Un étudiant avec cet email existe déjà'
      });
    }

    res.status(500).json({
      success: false,
      message: 'Erreur lors de la modification de l\'étudiant',
      error: error.message
    });
  }
};

// @desc    Supprimer un étudiant
// @route   DELETE /api/etudiants/:id
// @access  Public
const deleteStudent = async (req, res) => {
  try {
    const student = await Student.findById(req.params.id);

    if (!student) {
      return res.status(404).json({
        success: false,
        message: 'Étudiant non trouvé'
      });
    }

    await Student.findByIdAndDelete(req.params.id);

    res.json({
      success: true,
      message: 'Étudiant supprimé avec succès'
    });
  } catch (error) {
    if (error.name === 'CastError') {
      return res.status(400).json({
        success: false,
        message: 'ID d\'étudiant invalide'
      });
    }

    res.status(500).json({
      success: false,
      message: 'Erreur lors de la suppression de l\'étudiant',
      error: error.message
    });
  }
};

// @desc    Obtenir les statistiques des étudiants
// @route   GET /api/etudiants/stats
// @access  Public
const getStudentStats = async (req, res) => {
  try {
    const totalStudents = await Student.countDocuments();
    const activeStudents = await Student.countDocuments({ statut: 'actif' });
    const inactiveStudents = await Student.countDocuments({ statut: 'inactif' });
    const graduatedStudents = await Student.countDocuments({ statut: 'diplômé' });

    // Statistiques par classe
    const classeStats = await Student.aggregate([
      {
        $group: {
          _id: '$classe',
          count: { $sum: 1 }
        }
      },
      { $sort: { count: -1 } }
    ]);

    res.json({
      success: true,
      data: {
        total: totalStudents,
        actifs: activeStudents,
        inactifs: inactiveStudents,
        diplomes: graduatedStudents,
        parClasse: classeStats
      }
    });
  } catch (error) {
    res.status(500).json({
      success: false,
      message: 'Erreur lors de la récupération des statistiques',
      error: error.message
    });
  }
};

module.exports = {
  getAllStudents,
  getStudentById,
  createStudent,
  updateStudent,
  deleteStudent,
  getStudentStats
};