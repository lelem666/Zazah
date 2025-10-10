#include "ConfigGenerator.h"
#include "NetworkDevice.h"
#include "VendorTemplate.h"
#include <iostream>
#include <string>
#include <vector>
#include <memory>

void printUsage() {
    std::cout << "=== GÉNÉRATEUR DE CONFIGURATION RÉSEAU ===\n\n";
    std::cout << "Usage: NetworkConfigGenerator [options]\n\n";
    std::cout << "Options:\n";
    std::cout << "  --help, -h              Afficher cette aide\n";
    std::cout << "  --interactive, -i       Mode interactif\n";
    std::cout << "  --demo, -d              Mode démonstration\n";
    std::cout << "  --validate, -v          Valider une configuration existante\n";
    std::cout << "  --batch, -b <file>      Traitement par lot depuis un fichier\n";
    std::cout << "\nVendors supportés:\n";
    std::cout << "  - Cisco (IOS, NX-OS)\n";
    std::cout << "  - Juniper (Junos)\n";
    std::cout << "  - Huawei (VRP, CloudEngine)\n";
    std::cout << "  - Arista (EOS)\n\n";
}

void demonstrationMode() {
    std::cout << "\n=== MODE DÉMONSTRATION ===\n\n";
    
    // Créer un switch Cisco exemple
    NetworkDevice cisco_switch("SW-CORE-01", DeviceType::SWITCH, VendorType::CISCO);
    cisco_switch.setManagementIP("192.168.1.10");
    cisco_switch.setDomainName("example.com");
    
    // Ajouter des VLANs
    cisco_switch.addVLAN({10, "USERS", "VLAN des utilisateurs"});
    cisco_switch.addVLAN({20, "SERVERS", "VLAN des serveurs"});
    cisco_switch.addVLAN({30, "GUEST", "VLAN invités"});
    
    // Ajouter des interfaces
    Interface gi01 = {"GigabitEthernet0/1", "", "", "Connexion vers routeur", true, 0, "trunk"};
    gi01.allowed_vlans = {10, 20, 30};
    cisco_switch.addInterface(gi01);
    
    cisco_switch.addInterface({"GigabitEthernet0/2", "192.168.10.1", "255.255.255.0", "Interface VLAN 10", true, 10, "access"});
    cisco_switch.addInterface({"GigabitEthernet0/3", "", "", "Port utilisateur", true, 10, "access"});
    cisco_switch.addInterface({"GigabitEthernet0/4", "", "", "Port serveur", true, 20, "access"});
    
    // Créer un routeur Juniper exemple
    NetworkDevice juniper_router("RTR-EDGE-01", DeviceType::ROUTER, VendorType::JUNIPER);
    juniper_router.setManagementIP("192.168.1.1");
    
    // Ajouter des routes
    juniper_router.addRoute({"0.0.0.0/0", "10.0.0.1", "ge-0/0/0", 1});
    juniper_router.addRoute({"192.168.0.0/16", "192.168.1.254", "ge-0/0/1", 1});
    
    // Ajouter des interfaces
    juniper_router.addInterface({"ge-0/0/0", "10.0.0.2", "255.255.255.252", "WAN Interface", true});
    juniper_router.addInterface({"ge-0/0/1", "192.168.1.1", "255.255.255.0", "LAN Interface", true});
    
    // Créer un switch Huawei exemple
    NetworkDevice huawei_switch("SW-ACCESS-01", DeviceType::SWITCH, VendorType::HUAWEI);
    huawei_switch.setManagementIP("192.168.1.20");
    
    // Ajouter des VLANs
    huawei_switch.addVLAN({100, "MGMT", "VLAN de gestion"});
    huawei_switch.addVLAN({200, "DATA", "VLAN de données"});
    
    // Ajouter des interfaces
    huawei_switch.addInterface({"GigabitEthernet0/0/1", "", "", "Uplink vers core", true, 0, "trunk"});
    huawei_switch.addInterface({"GigabitEthernet0/0/2", "", "", "Port utilisateur 1", true, 200, "access"});
    
    // Générer les configurations
    ConfigGenerator generator;
    GenerationOptions options;
    options.include_comments = true;
    options.include_timestamp = true;
    options.validate_config = true;
    options.validation_level = ValidationLevel::ADVANCED;
    
    std::cout << "1. Configuration Switch Cisco:\n";
    std::cout << "================================\n";
    auto cisco_result = generator.generateConfiguration(cisco_switch, options);
    if (cisco_result.success) {
        std::cout << cisco_result.configuration << "\n";
        std::cout << "Validation: " << (cisco_result.validation_result.is_valid ? "SUCCÈS" : "ÉCHEC") << "\n";
        if (!cisco_result.validation_result.warnings.empty()) {
            std::cout << "Avertissements: " << cisco_result.validation_result.warnings.size() << "\n";
        }
    } else {
        std::cout << "Erreur: " << cisco_result.error_message << "\n";
    }
    
    std::cout << "\n2. Configuration Routeur Juniper:\n";
    std::cout << "==================================\n";
    auto juniper_result = generator.generateConfiguration(juniper_router, options);
    if (juniper_result.success) {
        std::cout << juniper_result.configuration << "\n";
        std::cout << "Validation: " << (juniper_result.validation_result.is_valid ? "SUCCÈS" : "ÉCHEC") << "\n";
    } else {
        std::cout << "Erreur: " << juniper_result.error_message << "\n";
    }
    
    std::cout << "\n3. Configuration Switch Huawei:\n";
    std::cout << "================================\n";
    auto huawei_result = generator.generateConfiguration(huawei_switch, options);
    if (huawei_result.success) {
        std::cout << huawei_result.configuration << "\n";
        std::cout << "Validation: " << (huawei_result.validation_result.is_valid ? "SUCCÈS" : "ÉCHEC") << "\n";
    } else {
        std::cout << "Erreur: " << huawei_result.error_message << "\n";
    }
    
    // Afficher les statistiques
    std::cout << "\n=== STATISTIQUES ===\n";
    auto stats = generator.getGenerationStatistics();
    for (const auto& pair : stats) {
        std::cout << pair.first << ": " << pair.second << "\n";
    }
}

void interactiveMode() {
    std::cout << "\n=== MODE INTERACTIF ===\n\n";
    
    ConfigGenerator generator;
    
    // Sélection du type d'équipement
    std::cout << "Sélectionnez le type d'équipement:\n";
    std::cout << "1. Switch\n";
    std::cout << "2. Routeur\n";
    std::cout << "3. Firewall\n";
    std::cout << "Choix (1-3): ";
    
    int device_choice;
    std::cin >> device_choice;
    
    DeviceType device_type;
    switch (device_choice) {
        case 1: device_type = DeviceType::SWITCH; break;
        case 2: device_type = DeviceType::ROUTER; break;
        case 3: device_type = DeviceType::FIREWALL; break;
        default: 
            std::cout << "Choix invalide, utilisation de Switch par défaut.\n";
            device_type = DeviceType::SWITCH;
            break;
    }
    
    // Sélection du vendor
    std::cout << "\nSélectionnez le vendor:\n";
    std::cout << "1. Cisco\n";
    std::cout << "2. Juniper\n";
    std::cout << "3. Huawei\n";
    std::cout << "4. Arista\n";
    std::cout << "Choix (1-4): ";
    
    int vendor_choice;
    std::cin >> vendor_choice;
    
    VendorType vendor_type;
    switch (vendor_choice) {
        case 1: vendor_type = VendorType::CISCO; break;
        case 2: vendor_type = VendorType::JUNIPER; break;
        case 3: vendor_type = VendorType::HUAWEI; break;
        case 4: vendor_type = VendorType::ARISTA; break;
        default:
            std::cout << "Choix invalide, utilisation de Cisco par défaut.\n";
            vendor_type = VendorType::CISCO;
            break;
    }
    
    // Saisie du nom d'hôte
    std::cout << "\nNom d'hôte de l'équipement: ";
    std::string hostname;
    std::cin >> hostname;
    
    // Créer l'équipement
    NetworkDevice device(hostname, device_type, vendor_type);
    
    // Saisie de l'IP de gestion
    std::cout << "Adresse IP de gestion (optionnel): ";
    std::string mgmt_ip;
    std::cin >> mgmt_ip;
    if (!mgmt_ip.empty() && mgmt_ip != "0") {
        device.setManagementIP(mgmt_ip);
    }
    
    // Configuration des VLANs pour les switches
    if (device_type == DeviceType::SWITCH) {
        std::cout << "\nConfiguration des VLANs (tapez 0 pour terminer):\n";
        while (true) {
            std::cout << "ID VLAN: ";
            int vlan_id;
            std::cin >> vlan_id;
            if (vlan_id == 0) break;
            
            std::cout << "Nom du VLAN: ";
            std::string vlan_name;
            std::cin >> vlan_name;
            
            device.addVLAN({vlan_id, vlan_name, ""});
        }
    }
    
    // Configuration des interfaces
    std::cout << "\nConfiguration des interfaces (tapez 'fin' pour terminer):\n";
    while (true) {
        std::cout << "Nom de l'interface: ";
        std::string interface_name;
        std::cin >> interface_name;
        if (interface_name == "fin") break;
        
        Interface iface;
        iface.name = interface_name;
        
        std::cout << "Description: ";
        std::cin.ignore(); // Ignorer le newline précédent
        std::getline(std::cin, iface.description);
        
        std::cout << "Adresse IP (optionnel): ";
        std::cin >> iface.ip_address;
        
        if (device_type == DeviceType::SWITCH) {
            std::cout << "VLAN ID: ";
            std::cin >> iface.vlan_id;
        }
        
        device.addInterface(iface);
    }
    
    // Génération de la configuration
    std::cout << "\n=== GÉNÉRATION DE LA CONFIGURATION ===\n";
    
    GenerationOptions options;
    options.include_comments = true;
    options.include_timestamp = true;
    options.validate_config = true;
    options.validation_level = ValidationLevel::ADVANCED;
    
    auto result = generator.generateConfiguration(device, options);
    
    if (result.success) {
        std::cout << "\nConfiguration générée avec succès!\n\n";
        std::cout << result.configuration << "\n";
        
        // Afficher les résultats de validation
        if (options.validate_config) {
            std::cout << "=== RÉSULTATS DE VALIDATION ===\n";
            std::cout << "Statut: " << (result.validation_result.is_valid ? "VALIDE" : "INVALIDE") << "\n";
            std::cout << "Erreurs: " << result.validation_result.errors.size() << "\n";
            std::cout << "Avertissements: " << result.validation_result.warnings.size() << "\n";
            
            if (!result.validation_result.errors.empty()) {
                std::cout << "\nErreurs détectées:\n";
                for (const auto& error : result.validation_result.errors) {
                    std::cout << "- " << error.message << "\n";
                }
            }
            
            if (!result.validation_result.warnings.empty()) {
                std::cout << "\nAvertissements:\n";
                for (const auto& warning : result.validation_result.warnings) {
                    std::cout << "- " << warning.message << "\n";
                }
            }
        }
        
        // Proposer de sauvegarder
        std::cout << "\nSauvegarder la configuration? (o/n): ";
        char save_choice;
        std::cin >> save_choice;
        
        if (save_choice == 'o' || save_choice == 'O') {
            std::string filename = hostname + "_config.txt";
            if (generator.exportConfiguration(result.configuration, filename)) {
                std::cout << "Configuration sauvegardée dans: " << filename << "\n";
            } else {
                std::cout << "Erreur lors de la sauvegarde.\n";
            }
        }
        
    } else {
        std::cout << "Erreur lors de la génération: " << result.error_message << "\n";
    }
}

int main(int argc, char* argv[]) {
    std::cout << "=== GÉNÉRATEUR DE CONFIGURATION RÉSEAU C++ ===\n";
    std::cout << "Version 1.0.0 - Support Cisco, Juniper, Huawei\n\n";
    
    // Traitement des arguments de ligne de commande
    if (argc > 1) {
        std::string arg = argv[1];
        
        if (arg == "--help" || arg == "-h") {
            printUsage();
            return 0;
        } else if (arg == "--demo" || arg == "-d") {
            demonstrationMode();
            return 0;
        } else if (arg == "--interactive" || arg == "-i") {
            interactiveMode();
            return 0;
        } else {
            std::cout << "Argument non reconnu: " << arg << "\n";
            printUsage();
            return 1;
        }
    }
    
    // Mode par défaut: démonstration
    std::cout << "Aucun argument spécifié, lancement du mode démonstration...\n";
    demonstrationMode();
    
    return 0;
}