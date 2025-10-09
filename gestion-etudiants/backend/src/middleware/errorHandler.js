const errorHandler = (err, req, res, next) => {
  let error = { ...err };
  error.message = err.message;

  // Log de l'erreur
  console.error(err);

  // Erreur de validation Mongoose
  if (err.name === 'ValidationError') {
    const message = Object.values(err.errors).map(val => val.message);
    error = {
      success: false,
      message: 'Erreur de validation',
      errors: message
    };
    return res.status(400).json(error);
  }

  // Erreur de duplication MongoDB
  if (err.code === 11000) {
    const message = 'Ressource déjà existante';
    error = {
      success: false,
      message
    };
    return res.status(400).json(error);
  }

  // Erreur ObjectId MongoDB
  if (err.name === 'CastError') {
    const message = 'Ressource non trouvée';
    error = {
      success: false,
      message
    };
    return res.status(404).json(error);
  }

  res.status(error.statusCode || 500).json({
    success: false,
    message: error.message || 'Erreur serveur'
  });
};

module.exports = errorHandler;