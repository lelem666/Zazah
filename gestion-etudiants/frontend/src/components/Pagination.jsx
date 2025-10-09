import React from 'react';

const Pagination = ({ currentPage, totalPages, onPageChange, totalStudents }) => {
  const handlePrevious = () => {
    if (currentPage > 1) {
      onPageChange(currentPage - 1);
    }
  };

  const handleNext = () => {
    if (currentPage < totalPages) {
      onPageChange(currentPage + 1);
    }
  };

  const handlePageClick = (page) => {
    onPageChange(page);
  };

  // Générer les numéros de pages à afficher
  const getPageNumbers = () => {
    const pages = [];
    const maxVisible = 5;
    
    if (totalPages <= maxVisible) {
      // Afficher toutes les pages si elles sont peu nombreuses
      for (let i = 1; i <= totalPages; i++) {
        pages.push(i);
      }
    } else {
      // Logique pour afficher les pages avec des ellipses
      if (currentPage <= 3) {
        pages.push(1, 2, 3, 4, '...', totalPages);
      } else if (currentPage >= totalPages - 2) {
        pages.push(1, '...', totalPages - 3, totalPages - 2, totalPages - 1, totalPages);
      } else {
        pages.push(1, '...', currentPage - 1, currentPage, currentPage + 1, '...', totalPages);
      }
    }
    
    return pages;
  };

  if (totalPages <= 1) {
    return null;
  }

  return (
    <div className="pagination">
      <button
        onClick={handlePrevious}
        disabled={currentPage === 1}
        className="btn btn-secondary btn-sm"
      >
        ← Précédent
      </button>

      <div className="pagination-numbers">
        {getPageNumbers().map((page, index) => (
          <React.Fragment key={index}>
            {page === '...' ? (
              <span className="pagination-ellipsis">...</span>
            ) : (
              <button
                onClick={() => handlePageClick(page)}
                className={`btn btn-sm ${
                  currentPage === page ? 'btn-primary' : 'btn-secondary'
                }`}
              >
                {page}
              </button>
            )}
          </React.Fragment>
        ))}
      </div>

      <button
        onClick={handleNext}
        disabled={currentPage === totalPages}
        className="btn btn-secondary btn-sm"
      >
        Suivant →
      </button>

      <div className="pagination-info">
        Page {currentPage} sur {totalPages} ({totalStudents} étudiants au total)
      </div>

      <style jsx>{`
        .pagination {
          display: flex;
          justify-content: center;
          align-items: center;
          gap: 0.5rem;
          margin-top: 2rem;
          flex-wrap: wrap;
        }

        .pagination-numbers {
          display: flex;
          gap: 0.25rem;
          align-items: center;
        }

        .pagination-ellipsis {
          padding: 0.5rem;
          color: #6b7280;
        }

        .pagination-info {
          margin: 0 1rem;
          font-size: 0.875rem;
          color: #6b7280;
          white-space: nowrap;
        }

        @media (max-width: 768px) {
          .pagination {
            flex-direction: column;
            gap: 1rem;
          }
          
          .pagination-info {
            margin: 0;
            order: -1;
          }
        }
      `}</style>
    </div>
  );
};

export default Pagination;