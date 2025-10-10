#include "ConfigGenerator.h"
#include "VersionManager.h"
#include "NetworkDevice.h"
#include <iostream>

int main() {
    std::cout << "=== EXEMPLE DE GESTION DES VERSIONS ===\n\n";
    
    try {
        // Créer un gestionnaire de versions
        auto version_manager = std::make_shared<VersionManager>("./example_versions");
        
        // Créer un générateur et associer le gestionnaire de versions
        ConfigGenerator generator;
        generator.setVersionManager(version_manager);
        
        // Créer un équipement de test
        NetworkDevice device("SW-PROD-01", DeviceType::SWITCH, VendorType::CISCO);
        device.setManagementIP("192.168.1.100");
        
        std::cout << "=== ÉVOLUTION DE LA CONFIGURATION ===\n\n";
        
        // Version 1: Configuration initiale
        std::cout << "1. Configuration initiale...\n";
        device.addVLAN({10, "USERS", "VLAN utilisateurs"});
        device.addInterface({"GigabitEthernet0/1", "", "", "Port utilisateur 1", true, 10, "access"});
        
        GenerationOptions options;
        options.save_version = true;
        options.validate_config = true;
        
        auto result1 = generator.generateConfiguration(device, options);
        if (result1.success) {
            std::cout << "   ✓ Version sauvegardée: " << result1.version_id << "\n";
        }
        
        // Version 2: Ajout d'un VLAN serveur
        std::cout << "\n2. Ajout du VLAN serveurs...\n";
        device.addVLAN({20, "SERVERS", "VLAN serveurs"});
        device.addInterface({"GigabitEthernet0/2", "", "", "Port serveur 1", true, 20, "access"});
        
        auto result2 = generator.generateConfiguration(device, options);
        if (result2.success) {
            std::cout << "   ✓ Version sauvegardée: " << result2.version_id << "\n";
        }
        
        // Version 3: Ajout d'un trunk
        std::cout << "\n3. Ajout d'un port trunk...\n";
        Interface trunk = {"GigabitEthernet0/24", "", "", "Trunk vers autre switch", true, 0, "trunk"};
        trunk.allowed_vlans = {10, 20};
        device.addInterface(trunk);
        
        auto result3 = generator.generateConfiguration(device, options);
        if (result3.success) {
            std::cout << "   ✓ Version sauvegardée: " << result3.version_id << "\n";
        }
        
        // Lister toutes les versions
        std::cout << "\n=== HISTORIQUE DES VERSIONS ===\n";
        auto versions = version_manager->listVersions("SW-PROD-01");
        
        for (size_t i = 0; i < versions.size(); ++i) {
            const auto& version = versions[i];
            auto time_t = std::chrono::system_clock::to_time_t(version.timestamp);
            
            std::cout << (i + 1) << ". Version " << version.version_id << "\n";
            std::cout << "   Date: " << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S") << "\n";
            std::cout << "   Auteur: " << version.author << "\n";
            std::cout << "   Description: " << version.description << "\n";
            std::cout << "   Checksum: " << version.checksum << "\n\n";
        }
        
        // Comparer deux versions
        if (versions.size() >= 2) {
            std::cout << "=== COMPARAISON DE VERSIONS ===\n";
            std::cout << "Comparaison entre la première et la dernière version:\n\n";
            
            auto diff = version_manager->compareVersions("SW-PROD-01", 
                                                       versions.back().version_id,  // Plus ancienne
                                                       versions.front().version_id); // Plus récente
            
            std::cout << "Résumé: " << diff.summary << "\n\n";
            
            if (!diff.added_lines.empty()) {
                std::cout << "Lignes ajoutées:\n";
                for (const auto& line : diff.added_lines) {
                    std::cout << "+ " << line << "\n";
                }
                std::cout << "\n";
            }
            
            if (!diff.removed_lines.empty()) {
                std::cout << "Lignes supprimées:\n";
                for (const auto& line : diff.removed_lines) {
                    std::cout << "- " << line << "\n";
                }
                std::cout << "\n";
            }
        }
        
        // Simulation d'un rollback
        if (versions.size() >= 2) {
            std::cout << "=== SIMULATION DE ROLLBACK ===\n";
            std::cout << "Rollback vers la version précédente...\n";
            
            std::string previous_version = versions[1].version_id; // Deuxième plus récente
            if (version_manager->rollbackToVersion("SW-PROD-01", previous_version)) {
                std::cout << "✓ Rollback effectué avec succès\n";
                
                // Vérifier les nouvelles versions
                auto updated_versions = version_manager->listVersions("SW-PROD-01");
                std::cout << "Nouvelles versions disponibles: " << updated_versions.size() << "\n";
            } else {
                std::cout << "✗ Erreur lors du rollback\n";
            }
        }
        
        // Statistiques
        std::cout << "\n=== STATISTIQUES DES VERSIONS ===\n";
        auto stats = version_manager->getVersionStatistics("SW-PROD-01");
        for (const auto& stat : stats) {
            std::cout << stat.first << ": " << stat.second << "\n";
        }
        
        // Rapport détaillé
        std::cout << "\n=== RAPPORT DÉTAILLÉ ===\n";
        std::string report = version_manager->generateVersionReport("SW-PROD-01");
        std::cout << report << "\n";
        
        // Recherche dans les versions
        std::cout << "\n=== RECHERCHE DANS LES VERSIONS ===\n";
        auto search_results = version_manager->searchVersions("SW-PROD-01", "serveur");
        std::cout << "Versions contenant 'serveur': " << search_results.size() << "\n";
        for (const auto& version : search_results) {
            std::cout << "- " << version.version_id << ": " << version.description << "\n";
        }
        
        // Nettoyage (garder seulement les 3 dernières versions)
        std::cout << "\n=== ARCHIVAGE ===\n";
        std::cout << "Archivage des anciennes versions (garder 3 versions)...\n";
        version_manager->archiveOldVersions("SW-PROD-01", 3);
        
        auto final_versions = version_manager->listVersions("SW-PROD-01");
        std::cout << "Versions restantes après archivage: " << final_versions.size() << "\n";
        
    } catch (const std::exception& e) {
        std::cout << "Erreur: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}