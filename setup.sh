#!/bin/bash

# Script de configuration rapide pour NetworkConfigGenerator
# Usage: ./setup.sh [--install-deps] [--build] [--test] [--demo]

set -e

# Couleurs
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
RED='\033[0;31m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Fonctions utilitaires
print_header() {
    echo -e "${BLUE}"
    echo "=================================================="
    echo "  NetworkConfigGenerator - Configuration Setup"
    echo "=================================================="
    echo -e "${NC}"
}

print_success() {
    echo -e "${GREEN}✓ $1${NC}"
}

print_warning() {
    echo -e "${YELLOW}⚠ $1${NC}"
}

print_error() {
    echo -e "${RED}✗ $1${NC}"
}

print_info() {
    echo -e "${BLUE}ℹ $1${NC}"
}

# Vérifier les prérequis
check_requirements() {
    print_info "Vérification des prérequis..."
    
    # Vérifier g++
    if command -v g++ &> /dev/null; then
        GCC_VERSION=$(g++ --version | head -n1)
        print_success "Compilateur C++ trouvé: $GCC_VERSION"
    else
        print_error "g++ non trouvé. Installation requise."
        return 1
    fi
    
    # Vérifier CMake
    if command -v cmake &> /dev/null; then
        CMAKE_VERSION=$(cmake --version | head -n1)
        print_success "CMake trouvé: $CMAKE_VERSION"
    else
        print_error "CMake non trouvé. Installation requise."
        return 1
    fi
    
    # Vérifier make
    if command -v make &> /dev/null; then
        print_success "Make trouvé"
    else
        print_error "Make non trouvé. Installation requise."
        return 1
    fi
    
    print_success "Tous les prérequis sont satisfaits"
}

# Installer les dépendances
install_dependencies() {
    print_info "Installation des dépendances..."
    
    if [[ "$OSTYPE" == "linux-gnu"* ]]; then
        # Linux
        if command -v apt-get &> /dev/null; then
            # Ubuntu/Debian
            print_info "Détection d'Ubuntu/Debian"
            sudo apt-get update
            sudo apt-get install -y build-essential cmake git
            sudo apt-get install -y nlohmann-json3-dev
            
            # GoogleTest (optionnel)
            if sudo apt-get install -y libgtest-dev 2>/dev/null; then
                print_success "GoogleTest installé"
            else
                print_warning "GoogleTest non installé (sera téléchargé automatiquement)"
            fi
            
        elif command -v yum &> /dev/null; then
            # CentOS/RHEL
            print_info "Détection de CentOS/RHEL"
            sudo yum groupinstall -y "Development Tools"
            sudo yum install -y cmake git
            print_warning "nlohmann-json sera téléchargé automatiquement"
            
        elif command -v dnf &> /dev/null; then
            # Fedora
            print_info "Détection de Fedora"
            sudo dnf groupinstall -y "Development Tools"
            sudo dnf install -y cmake git json-devel
            
        else
            print_warning "Gestionnaire de paquets non reconnu. Installation manuelle requise."
        fi
        
    elif [[ "$OSTYPE" == "darwin"* ]]; then
        # macOS
        print_info "Détection de macOS"
        if command -v brew &> /dev/null; then
            brew install cmake nlohmann-json googletest
            print_success "Dépendances installées via Homebrew"
        else
            print_warning "Homebrew non trouvé. Installation manuelle requise."
        fi
        
    else
        print_warning "OS non reconnu: $OSTYPE"
    fi
    
    print_success "Installation des dépendances terminée"
}

# Compiler le projet
build_project() {
    print_info "Compilation du projet..."
    
    # Créer le répertoire de build
    mkdir -p build
    cd build
    
    # Configuration CMake
    print_info "Configuration CMake..."
    cmake -DCMAKE_BUILD_TYPE=Release ..
    
    # Compilation
    print_info "Compilation en cours..."
    make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
    
    cd ..
    print_success "Compilation terminée"
}

# Exécuter les tests
run_tests() {
    print_info "Exécution des tests..."
    
    cd build
    
    # Reconfigurer avec les tests si nécessaire
    if [ ! -f "tests/NetworkConfigGenerator_tests" ]; then
        print_info "Configuration des tests..."
        cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTS=ON ..
        make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
    fi
    
    # Exécuter les tests
    if [ -f "tests/NetworkConfigGenerator_tests" ]; then
        print_info "Lancement des tests..."
        ctest --output-on-failure
        print_success "Tests terminés"
    else
        print_warning "Tests non disponibles"
    fi
    
    cd ..
}

# Lancer la démonstration
run_demo() {
    print_info "Lancement de la démonstration..."
    
    if [ -f "build/NetworkConfigGenerator" ]; then
        cd build
        ./NetworkConfigGenerator --demo
        cd ..
        print_success "Démonstration terminée"
    else
        print_error "Exécutable non trouvé. Compilation requise."
        return 1
    fi
}

# Créer la structure des répertoires
create_directories() {
    print_info "Création de la structure des répertoires..."
    
    mkdir -p config_versions
    mkdir -p generated_configs
    mkdir -p custom_templates
    
    print_success "Répertoires créés"
}

# Afficher l'aide
show_help() {
    echo "Usage: $0 [OPTIONS]"
    echo ""
    echo "Options:"
    echo "  --install-deps    Installer les dépendances système"
    echo "  --build          Compiler le projet"
    echo "  --test           Exécuter les tests"
    echo "  --demo           Lancer la démonstration"
    echo "  --all            Tout faire (deps + build + test + demo)"
    echo "  --help           Afficher cette aide"
    echo ""
    echo "Exemples:"
    echo "  $0 --all                    # Configuration complète"
    echo "  $0 --build --demo           # Compiler et démonstration"
    echo "  $0 --install-deps --build   # Installer deps et compiler"
}

# Fonction principale
main() {
    print_header
    
    # Analyser les arguments
    INSTALL_DEPS=false
    BUILD=false
    TEST=false
    DEMO=false
    ALL=false
    
    while [[ $# -gt 0 ]]; do
        case $1 in
            --install-deps)
                INSTALL_DEPS=true
                shift
                ;;
            --build)
                BUILD=true
                shift
                ;;
            --test)
                TEST=true
                shift
                ;;
            --demo)
                DEMO=true
                shift
                ;;
            --all)
                ALL=true
                shift
                ;;
            --help)
                show_help
                exit 0
                ;;
            *)
                print_error "Option inconnue: $1"
                show_help
                exit 1
                ;;
        esac
    done
    
    # Si --all est spécifié
    if [ "$ALL" = true ]; then
        INSTALL_DEPS=true
        BUILD=true
        TEST=true
        DEMO=true
    fi
    
    # Si aucune option n'est spécifiée, afficher l'aide
    if [ "$INSTALL_DEPS" = false ] && [ "$BUILD" = false ] && [ "$TEST" = false ] && [ "$DEMO" = false ]; then
        print_info "Aucune option spécifiée. Configuration minimale..."
        BUILD=true
        DEMO=true
    fi
    
    # Exécuter les étapes demandées
    if [ "$INSTALL_DEPS" = true ]; then
        install_dependencies
        echo ""
    fi
    
    # Toujours vérifier les prérequis avant de compiler
    if [ "$BUILD" = true ] || [ "$TEST" = true ]; then
        check_requirements
        echo ""
    fi
    
    # Créer les répertoires
    create_directories
    echo ""
    
    if [ "$BUILD" = true ]; then
        build_project
        echo ""
    fi
    
    if [ "$TEST" = true ]; then
        run_tests
        echo ""
    fi
    
    if [ "$DEMO" = true ]; then
        run_demo
        echo ""
    fi
    
    # Afficher les informations finales
    print_header
    print_success "Configuration terminée !"
    echo ""
    print_info "Commandes utiles :"
    echo "  make build          # Compiler"
    echo "  make test           # Tests"
    echo "  make demo           # Démonstration"
    echo "  make interactive    # Mode interactif"
    echo "  make clean          # Nettoyer"
    echo "  make help           # Aide"
    echo ""
    print_info "Fichiers générés dans :"
    echo "  build/              # Exécutables"
    echo "  config_versions/    # Versions de config"
    echo "  generated_configs/  # Configurations générées"
    echo ""
}

# Exécuter le script principal
main "$@"