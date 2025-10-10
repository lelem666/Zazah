#include "ConfigGenerator.h"
#include "NetworkDevice.h"
#include <iostream>
#include <vector>

int main() {
    std::cout << "=== EXEMPLE MULTI-VENDOR ===\n\n";
    
    try {
        ConfigGenerator generator;
        std::vector<NetworkDevice> devices;
        
        // 1. Switch Cisco
        NetworkDevice cisco_switch("SW-CORE-CISCO", DeviceType::SWITCH, VendorType::CISCO);
        cisco_switch.setManagementIP("192.168.1.10");
        cisco_switch.addVLAN({100, "PRODUCTION", "Réseau de production"});
        cisco_switch.addVLAN({200, "DEVELOPMENT", "Réseau de développement"});
        
        Interface cisco_int1 = {"GigabitEthernet1/0/1", "", "", "Connexion serveur prod", true, 100, "access"};
        Interface cisco_int2 = {"GigabitEthernet1/0/2", "", "", "Connexion serveur dev", true, 200, "access"};
        Interface cisco_trunk = {"GigabitEthernet1/0/24", "", "", "Trunk vers Juniper", true, 0, "trunk"};
        cisco_trunk.allowed_vlans = {100, 200};
        
        cisco_switch.addInterface(cisco_int1);
        cisco_switch.addInterface(cisco_int2);
        cisco_switch.addInterface(cisco_trunk);
        devices.push_back(cisco_switch);
        
        // 2. Routeur Juniper
        NetworkDevice juniper_router("RTR-EDGE-JUNIPER", DeviceType::ROUTER, VendorType::JUNIPER);
        juniper_router.setManagementIP("192.168.1.1");
        
        Interface jun_wan = {"ge-0/0/0", "203.0.113.2", "255.255.255.252", "Interface WAN", true};
        Interface jun_lan = {"ge-0/0/1", "192.168.1.1", "255.255.255.0", "Interface LAN", true};
        
        juniper_router.addInterface(jun_wan);
        juniper_router.addInterface(jun_lan);
        juniper_router.addRoute({"0.0.0.0/0", "203.0.113.1", "ge-0/0/0", 1});
        juniper_router.addRoute({"192.168.0.0/16", "192.168.1.254", "ge-0/0/1", 1});
        devices.push_back(juniper_router);
        
        // 3. Switch Huawei
        NetworkDevice huawei_switch("SW-ACCESS-HUAWEI", DeviceType::SWITCH, VendorType::HUAWEI);
        huawei_switch.setManagementIP("192.168.1.20");
        huawei_switch.addVLAN({300, "GUEST", "Réseau invités"});
        huawei_switch.addVLAN({400, "IOT", "Réseau IoT"});
        
        Interface huawei_int1 = {"GigabitEthernet0/0/1", "", "", "Port invité 1", true, 300, "access"};
        Interface huawei_int2 = {"GigabitEthernet0/0/2", "", "", "Capteur IoT", true, 400, "access"};
        Interface huawei_uplink = {"GigabitEthernet0/0/24", "", "", "Uplink vers core", true, 0, "trunk"};
        huawei_uplink.allowed_vlans = {300, 400};
        
        huawei_switch.addInterface(huawei_int1);
        huawei_switch.addInterface(huawei_int2);
        huawei_switch.addInterface(huawei_uplink);
        devices.push_back(huawei_switch);
        
        // Options de génération
        GenerationOptions options;
        options.include_comments = true;
        options.include_timestamp = true;
        options.validate_config = true;
        options.validation_level = ValidationLevel::ADVANCED;
        
        // Génération en lot
        std::cout << "Génération des configurations pour " << devices.size() << " équipements...\n\n";
        auto results = generator.generateBatchConfiguration(devices, options);
        
        // Afficher les résultats
        for (const auto& pair : results) {
            const std::string& device_name = pair.first;
            const GenerationResult& result = pair.second;
            
            std::cout << "=== " << device_name << " ===\n";
            
            if (result.success) {
                std::cout << "✓ Configuration générée avec succès\n";
                std::cout << "Validation: " << (result.validation_result.is_valid ? "VALIDE" : "INVALIDE") << "\n";
                std::cout << "Erreurs: " << result.validation_result.errors.size() << "\n";
                std::cout << "Avertissements: " << result.validation_result.warnings.size() << "\n";
                std::cout << "Temps: " << result.generation_time.count() << " ms\n";
                
                // Sauvegarder chaque configuration
                std::string filename = device_name + "_config.txt";
                if (generator.exportConfiguration(result.configuration, filename)) {
                    std::cout << "Sauvegardé dans: " << filename << "\n";
                }
                
                // Afficher un aperçu (premières lignes)
                std::cout << "\nAperçu de la configuration:\n";
                std::cout << "----------------------------\n";
                std::istringstream config_stream(result.configuration);
                std::string line;
                int line_count = 0;
                while (std::getline(config_stream, line) && line_count < 10) {
                    std::cout << line << "\n";
                    line_count++;
                }
                if (line_count >= 10) {
                    std::cout << "... (configuration complète dans le fichier)\n";
                }
                
            } else {
                std::cout << "✗ Erreur: " << result.error_message << "\n";
            }
            
            std::cout << "\n" << std::string(50, '=') << "\n\n";
        }
        
        // Statistiques globales
        std::cout << "=== STATISTIQUES GLOBALES ===\n";
        auto stats = generator.getGenerationStatistics();
        for (const auto& stat : stats) {
            std::cout << stat.first << ": " << stat.second << "\n";
        }
        
        std::cout << "\n=== TEMPLATES DISPONIBLES ===\n";
        auto templates = generator.listAvailableTemplates();
        for (const auto& template_name : templates) {
            std::cout << "- " << template_name << "\n";
        }
        
    } catch (const std::exception& e) {
        std::cout << "Erreur: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}