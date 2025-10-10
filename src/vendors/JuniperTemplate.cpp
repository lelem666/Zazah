#include "vendors/JuniperTemplate.h"
#include <sstream>
#include <regex>
#include <algorithm>

std::string JuniperTemplate::generateBasicConfig(const NetworkDevice& device) {
    std::stringstream config;
    
    config << generateJuniperHeader(device);
    config << "\n";
    
    // Configuration système de base
    config << "system {\n";
    config << indentJuniperConfig("host-name " + device.getHostname() + ";");
    config << indentJuniperConfig("domain-name example.com;");
    config << indentJuniperConfig("time-zone UTC;");
    config << indentJuniperConfig("root-authentication {");
    config << indentJuniperConfig("encrypted-password \"$1$...\";", 2);
    config << indentJuniperConfig("}");
    config << indentJuniperConfig("name-server {");
    config << indentJuniperConfig("8.8.8.8;", 2);
    config << indentJuniperConfig("8.8.4.4;", 2);
    config << indentJuniperConfig("}");
    config << indentJuniperConfig("services {");
    config << indentJuniperConfig("ssh;", 2);
    config << indentJuniperConfig("netconf {", 2);
    config << indentJuniperConfig("ssh;", 3);
    config << indentJuniperConfig("}", 2);
    config << indentJuniperConfig("}");
    config << "}\n";
    
    return config.str();
}

std::string JuniperTemplate::generateInterfaceConfig(const Interface& interface) {
    std::stringstream config;
    
    std::string hierarchy = getJuniperInterfaceHierarchy(interface.name);
    
    config << "interfaces {\n";
    config << indentJuniperConfig(hierarchy + " {");
    
    if (!interface.description.empty()) {
        config << indentJuniperConfig("description \"" + interface.description + "\";", 2);
    }
    
    if (interface.vlan_id > 0 && interface.access_mode == "access") {
        config << indentJuniperConfig("unit 0 {", 2);
        config << indentJuniperConfig("family ethernet-switching {", 3);
        config << indentJuniperConfig("vlan {", 4);
        config << indentJuniperConfig("members " + std::to_string(interface.vlan_id) + ";", 5);
        config << indentJuniperConfig("}", 4);
        config << indentJuniperConfig("}", 3);
        config << indentJuniperConfig("}", 2);
    } else if (interface.access_mode == "trunk") {
        config << indentJuniperConfig("unit 0 {", 2);
        config << indentJuniperConfig("family ethernet-switching {", 3);
        config << indentJuniperConfig("interface-mode trunk;", 4);
        config << indentJuniperConfig("vlan {", 4);
        config << indentJuniperConfig("members [ ", 5);
        for (size_t i = 0; i < interface.allowed_vlans.size(); ++i) {
            if (i > 0) config << " ";
            config << std::to_string(interface.allowed_vlans[i]);
        }
        config << " ];\n";
        config << indentJuniperConfig("}", 4);
        config << indentJuniperConfig("}", 3);
        config << indentJuniperConfig("}", 2);
    } else if (!interface.ip_address.empty()) {
        config << indentJuniperConfig("unit 0 {", 2);
        config << indentJuniperConfig("family inet {", 3);
        config << indentJuniperConfig("address " + interface.ip_address + "/24;", 4);
        config << indentJuniperConfig("}", 3);
        config << indentJuniperConfig("}", 2);
    }
    
    if (!interface.enabled) {
        config << indentJuniperConfig("disable;", 2);
    }
    
    config << indentJuniperConfig("}");
    config << "}\n";
    
    return config.str();
}

std::string JuniperTemplate::generateVLANConfig(const VLAN& vlan) {
    std::stringstream config;
    
    config << "vlans {\n";
    
    std::string vlan_name = vlan.name.empty() ? ("vlan" + std::to_string(vlan.id)) : vlan.name;
    
    config << indentJuniperConfig(vlan_name + " {");
    config << indentJuniperConfig("vlan-id " + std::to_string(vlan.id) + ";", 2);
    
    if (!vlan.description.empty()) {
        config << indentJuniperConfig("description \"" + vlan.description + "\";", 2);
    }
    
    config << indentJuniperConfig("}");
    config << "}\n";
    
    return config.str();
}

std::string JuniperTemplate::generateRoutingConfig(const RoutingEntry& route) {
    std::stringstream config;
    
    config << "routing-options {\n";
    config << indentJuniperConfig("static {");
    config << indentJuniperConfig("route " + route.network + " next-hop " + route.next_hop + ";", 2);
    config << indentJuniperConfig("}");
    config << "}\n";
    
    return config.str();
}

std::string JuniperTemplate::generateFullConfig(const NetworkDevice& device) {
    std::stringstream config;
    
    // En-tête et configuration système
    config << generateBasicConfig(device);
    config << "\n";
    
    // VLANs
    if (!device.getVLANs().empty()) {
        config << "/* Configuration des VLANs */\n";
        for (const auto& vlan : device.getVLANs()) {
            config << generateVLANConfig(vlan);
        }
        config << "\n";
    }
    
    // Interfaces
    if (!device.getInterfaces().empty()) {
        config << "/* Configuration des interfaces */\n";
        for (const auto& interface : device.getInterfaces()) {
            config << generateInterfaceConfig(interface);
        }
        config << "\n";
    }
    
    // Routage
    if (!device.getRoutes().empty()) {
        config << "/* Configuration du routage */\n";
        for (const auto& route : device.getRoutes()) {
            config << generateRoutingConfig(route);
        }
        config << "\n";
    }
    
    // Configuration spécifique selon le type d'équipement
    switch (device.getDeviceType()) {
        case DeviceType::SWITCH:
            config << generateVLANSwitchingConfig(device);
            break;
        case DeviceType::ROUTER:
            config << "routing-options {\n";
            config << indentJuniperConfig("forwarding-table {");
            config << indentJuniperConfig("export load-balance;", 2);
            config << indentJuniperConfig("}");
            config << "}\n";
            break;
        default:
            break;
    }
    
    config << generateJuniperFooter();
    
    return config.str();
}

bool JuniperTemplate::validateHostname(const std::string& hostname) {
    // Règles Juniper pour les noms d'hôte
    if (hostname.empty() || hostname.length() > 255) {
        return false;
    }
    
    // Doit commencer par une lettre
    if (!std::isalpha(hostname[0])) {
        return false;
    }
    
    // Ne peut contenir que des lettres, chiffres, tirets et underscores
    std::regex hostname_regex("^[a-zA-Z][a-zA-Z0-9_-]*$");
    return std::regex_match(hostname, hostname_regex);
}

bool JuniperTemplate::validateInterfaceName(const std::string& interface_name) {
    return isValidJuniperInterfaceName(interface_name);
}

std::string JuniperTemplate::generateJunosConfig(const NetworkDevice& device) {
    // Configuration spécifique Junos
    std::stringstream config;
    
    config << "version 20.4R3;\n";
    config << "\n";
    
    config << generateFullConfig(device);
    
    return config.str();
}

std::string JuniperTemplate::generateEXConfig(const NetworkDevice& device) {
    // Configuration spécifique pour switches EX
    std::stringstream config;
    
    config << generateJunosConfig(device);
    
    // Configuration spécifique EX
    config << "ethernet-switching-options {\n";
    config << indentJuniperConfig("storm-control {");
    config << indentJuniperConfig("interface all;", 2);
    config << indentJuniperConfig("}");
    config << "}\n";
    
    return config.str();
}

std::string JuniperTemplate::generateVLANSwitchingConfig(const NetworkDevice& device) {
    std::stringstream config;
    
    config << "/* Configuration Ethernet Switching */\n";
    config << "ethernet-switching-options {\n";
    config << indentJuniperConfig("storm-control {");
    config << indentJuniperConfig("interface all;", 2);
    config << indentJuniperConfig("}");
    config << indentJuniperConfig("bpdu-block {");
    config << indentJuniperConfig("interface all;", 2);
    config << indentJuniperConfig("}");
    config << "}\n";
    
    return config.str();
}

std::string JuniperTemplate::generateLAGConfig(const std::vector<Interface>& interfaces, 
                                             const std::string& lag_name) {
    std::stringstream config;
    
    if (interfaces.size() < 2) {
        return "";
    }
    
    config << "/* Configuration Link Aggregation */\n";
    config << "interfaces {\n";
    
    // Configuration du LAG
    config << indentJuniperConfig(lag_name + " {");
    config << indentJuniperConfig("aggregated-ether-options {", 2);
    config << indentJuniperConfig("lacp {", 3);
    config << indentJuniperConfig("active;", 4);
    config << indentJuniperConfig("}", 3);
    config << indentJuniperConfig("}", 2);
    config << indentJuniperConfig("unit 0 {", 2);
    config << indentJuniperConfig("family ethernet-switching {", 3);
    config << indentJuniperConfig("interface-mode trunk;", 4);
    config << indentJuniperConfig("}", 3);
    config << indentJuniperConfig("}", 2);
    config << indentJuniperConfig("}");
    
    // Configuration des interfaces membres
    for (const auto& interface : interfaces) {
        config << indentJuniperConfig(getJuniperInterfaceHierarchy(interface.name) + " {");
        config << indentJuniperConfig("gigether-options {", 2);
        config << indentJuniperConfig("802.3ad " + lag_name + ";", 3);
        config << indentJuniperConfig("}", 2);
        config << indentJuniperConfig("}");
    }
    
    config << "}\n";
    
    return config.str();
}

// Méthodes privées

std::string JuniperTemplate::generateJuniperHeader(const NetworkDevice& device) {
    std::stringstream header;
    
    header << formatComment("Configuration générée automatiquement") << "\n";
    header << formatComment("Équipement: " + device.getHostname()) << "\n";
    header << formatComment("Type: " + device.getDeviceTypeString()) << "\n";
    header << formatComment("Vendor: " + device.getVendorTypeString()) << "\n";
    header << formatComment("Date: " + getCurrentTimestamp()) << "\n";
    
    return header.str();
}

std::string JuniperTemplate::generateJuniperFooter() {
    std::stringstream footer;
    
    footer << "\n";
    footer << "/* Fin de configuration */\n";
    
    return footer.str();
}


std::string JuniperTemplate::getJuniperInterfaceHierarchy(const std::string& interface_name) {
    // Convertir les noms d'interface en hiérarchie Juniper
    if (interface_name.find("GigabitEthernet") == 0) {
        std::string number = interface_name.substr(15); // Après "GigabitEthernet"
        std::replace(number.begin(), number.end(), '/', '-');
        return "ge-" + number;
    } else if (interface_name.find("FastEthernet") == 0) {
        std::string number = interface_name.substr(12); // Après "FastEthernet"
        std::replace(number.begin(), number.end(), '/', '-');
        return "fe-" + number;
    } else if (interface_name.find("TenGigabitEthernet") == 0) {
        std::string number = interface_name.substr(18); // Après "TenGigabitEthernet"
        std::replace(number.begin(), number.end(), '/', '-');
        return "xe-" + number;
    } else if (interface_name.find("ae") == 0) {
        return interface_name; // Déjà au format Juniper
    }
    
    return interface_name;
}

bool JuniperTemplate::isValidJuniperInterfaceName(const std::string& name) {
    // Expressions régulières pour les noms d'interface Juniper valides
    std::vector<std::regex> valid_patterns = {
        std::regex(R"(^ge-\d+/\d+/\d+$)"),
        std::regex(R"(^fe-\d+/\d+/\d+$)"),
        std::regex(R"(^xe-\d+/\d+/\d+$)"),
        std::regex(R"(^et-\d+/\d+/\d+$)"),
        std::regex(R"(^ae\d+$)"),
        std::regex(R"(^lo\d+$)"),
        std::regex(R"(^irb$)"),
        std::regex(R"(^vlan\.\d+$)"),
        std::regex(R"(^me\d+$)"),
        std::regex(R"(^GigabitEthernet\d+/\d+(/\d+)?$)"), // Format Cisco accepté pour conversion
        std::regex(R"(^FastEthernet\d+/\d+(/\d+)?$)"),
        std::regex(R"(^TenGigabitEthernet\d+/\d+(/\d+)?$)")
    };
    
    for (const auto& pattern : valid_patterns) {
        if (std::regex_match(name, pattern)) {
            return true;
        }
    }
    
    return false;
}

std::string JuniperTemplate::indentJuniperConfig(const std::string& config, int level) {
    std::string indent(level * 4, ' '); // 4 espaces par niveau
    return indent + config + "\n";
}