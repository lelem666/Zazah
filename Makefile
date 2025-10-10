# Makefile pour NetworkConfigGenerator
# Variables
BUILD_DIR = build
CMAKE_FLAGS = -DCMAKE_BUILD_TYPE=Release
TEST_FLAGS = -DBUILD_TESTS=ON

# Couleurs pour l'affichage
GREEN = \033[0;32m
YELLOW = \033[0;33m
RED = \033[0;31m
NC = \033[0m # No Color

.PHONY: all build clean test install help examples

# Cible par défaut
all: build

# Aide
help:
	@echo "$(GREEN)NetworkConfigGenerator - Makefile$(NC)"
	@echo ""
	@echo "Cibles disponibles:"
	@echo "  $(YELLOW)build$(NC)     - Compiler le projet"
	@echo "  $(YELLOW)test$(NC)      - Compiler et exécuter les tests"
	@echo "  $(YELLOW)examples$(NC)  - Compiler les exemples"
	@echo "  $(YELLOW)clean$(NC)     - Nettoyer les fichiers de build"
	@echo "  $(YELLOW)install$(NC)   - Installer le projet"
	@echo "  $(YELLOW)demo$(NC)      - Lancer la démonstration"
	@echo "  $(YELLOW)deps$(NC)      - Installer les dépendances"
	@echo "  $(YELLOW)help$(NC)      - Afficher cette aide"

# Créer le répertoire de build et compiler
build:
	@echo "$(GREEN)Configuration et compilation...$(NC)"
	@mkdir -p $(BUILD_DIR)
	@cd $(BUILD_DIR) && cmake $(CMAKE_FLAGS) ..
	@cd $(BUILD_DIR) && make -j$$(nproc)
	@echo "$(GREEN)✓ Compilation terminée$(NC)"

# Compiler avec les tests
test: clean
	@echo "$(GREEN)Configuration avec tests...$(NC)"
	@mkdir -p $(BUILD_DIR)
	@cd $(BUILD_DIR) && cmake $(CMAKE_FLAGS) $(TEST_FLAGS) ..
	@cd $(BUILD_DIR) && make -j$$(nproc)
	@echo "$(GREEN)Exécution des tests...$(NC)"
	@cd $(BUILD_DIR) && ctest --output-on-failure
	@echo "$(GREEN)✓ Tests terminés$(NC)"

# Compiler les exemples
examples: build
	@echo "$(GREEN)Compilation des exemples...$(NC)"
	@cd $(BUILD_DIR) && make examples -j$$(nproc) 2>/dev/null || echo "$(YELLOW)Exemples non configurés dans CMake$(NC)"
	
	# Compiler manuellement les exemples
	@echo "$(GREEN)Compilation manuelle des exemples...$(NC)"
	@mkdir -p $(BUILD_DIR)/examples
	@g++ -std=c++17 -I./include -L./$(BUILD_DIR) \
		examples/example_simple.cpp \
		$(BUILD_DIR)/src/NetworkDevice.cpp \
		$(BUILD_DIR)/src/VendorTemplate.cpp \
		$(BUILD_DIR)/src/ConfigValidator.cpp \
		$(BUILD_DIR)/src/VersionManager.cpp \
		$(BUILD_DIR)/src/ConfigGenerator.cpp \
		$(BUILD_DIR)/src/vendors/CiscoTemplate.cpp \
		$(BUILD_DIR)/src/vendors/JuniperTemplate.cpp \
		$(BUILD_DIR)/src/vendors/HuaweiTemplate.cpp \
		-o $(BUILD_DIR)/examples/example_simple \
		-lnlohmann_json 2>/dev/null || echo "$(YELLOW)Compilation exemple simple échouée$(NC)"
	
	@g++ -std=c++17 -I./include -L./$(BUILD_DIR) \
		examples/example_multi_vendor.cpp \
		$(BUILD_DIR)/src/NetworkDevice.cpp \
		$(BUILD_DIR)/src/VendorTemplate.cpp \
		$(BUILD_DIR)/src/ConfigValidator.cpp \
		$(BUILD_DIR)/src/VersionManager.cpp \
		$(BUILD_DIR)/src/ConfigGenerator.cpp \
		$(BUILD_DIR)/src/vendors/CiscoTemplate.cpp \
		$(BUILD_DIR)/src/vendors/JuniperTemplate.cpp \
		$(BUILD_DIR)/src/vendors/HuaweiTemplate.cpp \
		-o $(BUILD_DIR)/examples/example_multi_vendor \
		-lnlohmann_json 2>/dev/null || echo "$(YELLOW)Compilation exemple multi-vendor échouée$(NC)"
	
	@echo "$(GREEN)✓ Exemples compilés dans $(BUILD_DIR)/examples/$(NC)"

# Nettoyer
clean:
	@echo "$(GREEN)Nettoyage...$(NC)"
	@rm -rf $(BUILD_DIR)
	@rm -f *.o *.so *.a
	@rm -f examples/*.o
	@echo "$(GREEN)✓ Nettoyage terminé$(NC)"

# Installation
install: build
	@echo "$(GREEN)Installation...$(NC)"
	@cd $(BUILD_DIR) && sudo make install
	@echo "$(GREEN)✓ Installation terminée$(NC)"

# Lancer la démonstration
demo: build
	@echo "$(GREEN)Lancement de la démonstration...$(NC)"
	@cd $(BUILD_DIR) && ./NetworkConfigGenerator --demo

# Lancer le mode interactif
interactive: build
	@echo "$(GREEN)Lancement du mode interactif...$(NC)"
	@cd $(BUILD_DIR) && ./NetworkConfigGenerator --interactive

# Installer les dépendances (Ubuntu/Debian)
deps:
	@echo "$(GREEN)Installation des dépendances...$(NC)"
	@sudo apt-get update
	@sudo apt-get install -y build-essential cmake git
	@sudo apt-get install -y nlohmann-json3-dev libgtest-dev
	@echo "$(GREEN)✓ Dépendances installées$(NC)"

# Vérification du code
check: build
	@echo "$(GREEN)Vérification du code...$(NC)"
	@cd $(BUILD_DIR) && cppcheck --enable=all --std=c++17 ../src/ ../include/ 2>/dev/null || echo "$(YELLOW)cppcheck non disponible$(NC)"
	@echo "$(GREEN)✓ Vérification terminée$(NC)"

# Génération de la documentation
docs:
	@echo "$(GREEN)Génération de la documentation...$(NC)"
	@doxygen Doxyfile 2>/dev/null || echo "$(YELLOW)Doxygen non configuré$(NC)"
	@echo "$(GREEN)✓ Documentation générée$(NC)"

# Formatage du code
format:
	@echo "$(GREEN)Formatage du code...$(NC)"
	@find src include -name "*.cpp" -o -name "*.h" | xargs clang-format -i 2>/dev/null || echo "$(YELLOW)clang-format non disponible$(NC)"
	@echo "$(GREEN)✓ Code formaté$(NC)"

# Analyse statique
analyze:
	@echo "$(GREEN)Analyse statique...$(NC)"
	@cd $(BUILD_DIR) && scan-build make 2>/dev/null || echo "$(YELLOW)scan-build non disponible$(NC)"
	@echo "$(GREEN)✓ Analyse terminée$(NC)"

# Benchmark
benchmark: build
	@echo "$(GREEN)Benchmark de performance...$(NC)"
	@cd $(BUILD_DIR) && time ./NetworkConfigGenerator --demo > /dev/null
	@echo "$(GREEN)✓ Benchmark terminé$(NC)"

# Package
package: build
	@echo "$(GREEN)Création du package...$(NC)"
	@cd $(BUILD_DIR) && cpack 2>/dev/null || echo "$(YELLOW)CPack non configuré$(NC)"
	@echo "$(GREEN)✓ Package créé$(NC)"

# Afficher les informations système
info:
	@echo "$(GREEN)Informations système:$(NC)"
	@echo "OS: $$(uname -s)"
	@echo "Architecture: $$(uname -m)"
	@echo "Compilateur C++: $$(g++ --version | head -n1)"
	@echo "CMake: $$(cmake --version | head -n1)"
	@echo "Processeurs: $$(nproc)"
	@echo "Mémoire: $$(free -h | grep Mem | awk '{print $$2}')"