#include "ConfigGenerator.h"
#include "NetworkDevice.h"
#include <iostream>

int main() {
    std::cout << "=== EXEMPLE SIMPLE DE GÉNÉRATION DE CONFIGURATION ===\n\n";
    
    try {
        // Créer un switch Cisco simple
        NetworkDevice switch_device("SW-OFFICE-01", DeviceType::SWITCH, VendorType::CISCO);
        switch_device.setManagementIP("192.168.1.10");
        
        // Ajouter quelques VLANs
        switch_device.addVLAN({10, "USERS", "VLAN des utilisateurs"});
        switch_device.addVLAN({20, "PRINTERS", "VLAN des imprimantes"});
        switch_device.addVLAN({99, "MANAGEMENT", "VLAN de gestion"});
        
        // Ajouter des interfaces
        Interface gi01 = {"GigabitEthernet0/1", "", "", "Port utilisateur 1", true, 10, "access"};
        Interface gi02 = {"GigabitEthernet0/2", "", "", "Port utilisateur 2", true, 10, "access"};
        Interface gi03 = {"GigabitEthernet0/3", "", "", "Port imprimante", true, 20, "access"};
        Interface gi24 = {"GigabitEthernet0/24", "", "", "Uplink vers routeur", true, 0, "trunk"};
        gi24.allowed_vlans = {10, 20, 99};
        
        switch_device.addInterface(gi01);
        switch_device.addInterface(gi02);
        switch_device.addInterface(gi03);
        switch_device.addInterface(gi24);
        
        // Créer le générateur
        ConfigGenerator generator;
        
        // Options de génération
        GenerationOptions options;
        options.include_comments = true;
        options.include_timestamp = true;
        options.validate_config = true;
        options.validation_level = ValidationLevel::BASIC;
        
        // Générer la configuration
        std::cout << "Génération de la configuration...\n";
        GenerationResult result = generator.generateConfiguration(switch_device, options);
        
        if (result.success) {
            std::cout << "\n=== CONFIGURATION GÉNÉRÉE ===\n";
            std::cout << result.configuration << "\n";
            
            std::cout << "=== RÉSULTATS DE VALIDATION ===\n";
            std::cout << "Statut: " << (result.validation_result.is_valid ? "VALIDE" : "INVALIDE") << "\n";
            std::cout << "Erreurs: " << result.validation_result.errors.size() << "\n";
            std::cout << "Avertissements: " << result.validation_result.warnings.size() << "\n";
            std::cout << "Temps de génération: " << result.generation_time.count() << " ms\n";
            
            // Sauvegarder la configuration
            if (generator.exportConfiguration(result.configuration, "switch_config.txt")) {
                std::cout << "\nConfiguration sauvegardée dans 'switch_config.txt'\n";
            }
            
        } else {
            std::cout << "Erreur lors de la génération: " << result.error_message << "\n";
        }
        
    } catch (const std::exception& e) {
        std::cout << "Erreur: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}