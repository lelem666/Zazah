#include "vendors/CiscoTemplate.h"
#include <sstream>
#include <regex>
#include <algorithm>

std::string CiscoTemplate::generateBasicConfig(const NetworkDevice& device) {
    std::stringstream config;
    
    config << generateCiscoHeader(device);
    config << "\n";
    
    // Configuration de base
    config << "hostname " << device.getHostname() << "\n";
    
    if (!device.getManagementIP().empty()) {
        config << "!\n";
        config << "interface Management1\n";
        config << " ip address " << device.getManagementIP() << " 255.255.255.0\n";
        config << " no shutdown\n";
    }
    
    // Configuration globale
    config << "!\n";
    config << "ip domain-name example.com\n";
    config << "ip name-server 8.8.8.8\n";
    config << "!\n";
    config << "spanning-tree mode rapid-pvst\n";
    config << "!\n";
    
    return config.str();
}

std::string CiscoTemplate::generateInterfaceConfig(const Interface& interface) {
    std::stringstream config;
    
    config << "interface " << interface.name << "\n";
    
    if (!interface.description.empty()) {
        config << " description " << interface.description << "\n";
    }
    
    if (!interface.ip_address.empty()) {
        config << " ip address " << interface.ip_address;
        if (!interface.subnet_mask.empty()) {
            config << " " << interface.subnet_mask;
        } else {
            config << " 255.255.255.0";
        }
        config << "\n";
    }
    
    // Configuration VLAN
    if (interface.vlan_id > 0) {
        if (interface.access_mode == "access") {
            config << " switchport mode access\n";
            config << " switchport access vlan " << interface.vlan_id << "\n";
        } else if (interface.access_mode == "trunk") {
            config << " switchport mode trunk\n";
            if (!interface.allowed_vlans.empty()) {
                config << " switchport trunk allowed vlan ";
                for (size_t i = 0; i < interface.allowed_vlans.size(); ++i) {
                    if (i > 0) config << ",";
                    config << interface.allowed_vlans[i];
                }
                config << "\n";
            }
        }
    }
    
    if (interface.enabled) {
        config << " no shutdown\n";
    } else {
        config << " shutdown\n";
    }
    
    config << "!\n";
    
    return config.str();
}

std::string CiscoTemplate::generateVLANConfig(const VLAN& vlan) {
    std::stringstream config;
    
    config << "vlan " << vlan.id << "\n";
    
    if (!vlan.name.empty()) {
        config << " name " << vlan.name << "\n";
    }
    
    config << "!\n";
    
    return config.str();
}

std::string CiscoTemplate::generateRoutingConfig(const RoutingEntry& route) {
    std::stringstream config;
    
    config << "ip route " << route.network << " " << route.next_hop;
    
    if (route.metric > 1) {
        config << " " << route.metric;
    }
    
    config << "\n";
    
    return config.str();
}

std::string CiscoTemplate::generateFullConfig(const NetworkDevice& device) {
    std::stringstream config;
    
    // En-tête et configuration de base
    config << generateBasicConfig(device);
    
    // VLANs
    if (!device.getVLANs().empty()) {
        config << "!\n" << formatComment("Configuration des VLANs") << "\n";
        for (const auto& vlan : device.getVLANs()) {
            config << generateVLANConfig(vlan);
        }
    }
    
    // Interfaces
    if (!device.getInterfaces().empty()) {
        config << "!\n" << formatComment("Configuration des interfaces") << "\n";
        for (const auto& interface : device.getInterfaces()) {
            config << generateInterfaceConfig(interface);
        }
    }
    
    // Routage
    if (!device.getRoutes().empty()) {
        config << "!\n" << formatComment("Configuration du routage") << "\n";
        for (const auto& route : device.getRoutes()) {
            config << generateRoutingConfig(route);
        }
        config << "!\n";
    }
    
    // Configuration spécifique selon le type d'équipement
    switch (device.getDeviceType()) {
        case DeviceType::SWITCH:
            config << generateSpanningTreeConfig(device);
            break;
        case DeviceType::ROUTER:
            config << "!\n" << formatComment("Configuration routeur") << "\n";
            config << "ip routing\n";
            config << "!\n";
            break;
        default:
            break;
    }
    
    config << generateCiscoFooter();
    
    return config.str();
}

bool CiscoTemplate::validateHostname(const std::string& hostname) {
    // Règles Cisco pour les noms d'hôte
    if (hostname.empty() || hostname.length() > 63) {
        return false;
    }
    
    // Doit commencer par une lettre ou un chiffre
    if (!std::isalnum(hostname[0])) {
        return false;
    }
    
    // Ne peut contenir que des lettres, chiffres et tirets
    std::regex hostname_regex("^[a-zA-Z0-9][a-zA-Z0-9-]*[a-zA-Z0-9]$|^[a-zA-Z0-9]$");
    return std::regex_match(hostname, hostname_regex);
}

bool CiscoTemplate::validateInterfaceName(const std::string& interface_name) {
    return isValidCiscoInterfaceName(interface_name);
}

std::string CiscoTemplate::generateIOSConfig(const NetworkDevice& device) {
    // Configuration spécifique IOS
    std::stringstream config;
    
    config << "version 15.2\n";
    config << "service timestamps debug datetime msec\n";
    config << "service timestamps log datetime msec\n";
    config << "service password-encryption\n";
    config << "!\n";
    
    config << generateFullConfig(device);
    
    config << "!\n";
    config << "line con 0\n";
    config << " logging synchronous\n";
    config << "line vty 0 4\n";
    config << " transport input ssh\n";
    config << "!\n";
    config << "end\n";
    
    return config.str();
}

std::string CiscoTemplate::generateNXOSConfig(const NetworkDevice& device) {
    // Configuration spécifique NX-OS
    std::stringstream config;
    
    config << "version 9.3\n";
    config << "!\n";
    config << "feature telnet\n";
    config << "feature ssh\n";
    config << "!\n";
    
    config << generateFullConfig(device);
    
    return config.str();
}

std::string CiscoTemplate::generateVTPConfig(const NetworkDevice& device) {
    std::stringstream config;
    
    config << "!\n" << formatComment("Configuration VTP") << "\n";
    config << "vtp mode transparent\n";
    config << "vtp domain " << device.getHostname() << "_domain\n";
    config << "!\n";
    
    return config.str();
}

std::string CiscoTemplate::generateSpanningTreeConfig(const NetworkDevice& device) {
    std::stringstream config;
    
    config << "!\n" << formatComment("Configuration Spanning Tree") << "\n";
    config << "spanning-tree mode rapid-pvst\n";
    config << "spanning-tree extend system-id\n";
    
    // Configuration par VLAN
    for (const auto& vlan : device.getVLANs()) {
        if (vlan.id != 1) { // VLAN 1 par défaut
            config << "spanning-tree vlan " << vlan.id << " priority 32768\n";
        }
    }
    
    config << "!\n";
    
    return config.str();
}

std::string CiscoTemplate::generateEtherChannelConfig(const std::vector<Interface>& interfaces) {
    std::stringstream config;
    
    if (interfaces.size() < 2) {
        return "";
    }
    
    config << "!\n" << formatComment("Configuration EtherChannel") << "\n";
    
    // Supposer que toutes les interfaces font partie du même channel
    int channel_id = 1;
    
    for (const auto& interface : interfaces) {
        config << "interface " << interface.name << "\n";
        config << " channel-group " << channel_id << " mode active\n";
        config << "!\n";
    }
    
    config << "interface Port-channel" << channel_id << "\n";
    config << " switchport mode trunk\n";
    config << " no shutdown\n";
    config << "!\n";
    
    return config.str();
}

std::string CiscoTemplate::generateHSRPConfig(const Interface& interface, int group_id, 
                                            const std::string& virtual_ip) {
    std::stringstream config;
    
    config << "interface " << interface.name << "\n";
    config << " standby " << group_id << " ip " << virtual_ip << "\n";
    config << " standby " << group_id << " priority 110\n";
    config << " standby " << group_id << " preempt\n";
    config << "!\n";
    
    return config.str();
}

// Méthodes privées

std::string CiscoTemplate::generateCiscoHeader(const NetworkDevice& device) {
    std::stringstream header;
    
    header << formatComment("Configuration générée automatiquement") << "\n";
    header << formatComment("Équipement: " + device.getHostname()) << "\n";
    header << formatComment("Type: " + device.getDeviceTypeString()) << "\n";
    header << formatComment("Vendor: " + device.getVendorTypeString()) << "\n";
    header << formatComment("Date: " + getCurrentTimestamp()) << "\n";
    
    return header.str();
}

std::string CiscoTemplate::generateCiscoFooter() {
    std::stringstream footer;
    
    footer << "!\n";
    footer << formatComment("Fin de configuration") << "\n";
    
    return footer.str();
}

std::string CiscoTemplate::formatCiscoInterface(const Interface& interface) {
    return generateInterfaceConfig(interface);
}

std::string CiscoTemplate::getCiscoInterfaceType(const std::string& interface_name) {
    if (interface_name.find("GigabitEthernet") == 0) {
        return "GigabitEthernet";
    } else if (interface_name.find("FastEthernet") == 0) {
        return "FastEthernet";
    } else if (interface_name.find("Ethernet") == 0) {
        return "Ethernet";
    } else if (interface_name.find("Serial") == 0) {
        return "Serial";
    } else if (interface_name.find("Loopback") == 0) {
        return "Loopback";
    } else if (interface_name.find("Vlan") == 0) {
        return "Vlan";
    }
    
    return "Unknown";
}

bool CiscoTemplate::isValidCiscoInterfaceName(const std::string& name) {
    // Expressions régulières pour les noms d'interface Cisco valides
    std::vector<std::regex> valid_patterns = {
        std::regex(R"(^GigabitEthernet\d+/\d+(/\d+)?$)"),
        std::regex(R"(^FastEthernet\d+/\d+(/\d+)?$)"),
        std::regex(R"(^Ethernet\d+/\d+(/\d+)?$)"),
        std::regex(R"(^Serial\d+/\d+(/\d+)?$)"),
        std::regex(R"(^Loopback\d+$)"),
        std::regex(R"(^Vlan\d+$)"),
        std::regex(R"(^Port-channel\d+$)"),
        std::regex(R"(^Management\d+$)"),
        std::regex(R"(^TenGigabitEthernet\d+/\d+(/\d+)?$)"),
        std::regex(R"(^FortyGigabitEthernet\d+/\d+(/\d+)?$)")
    };
    
    for (const auto& pattern : valid_patterns) {
        if (std::regex_match(name, pattern)) {
            return true;
        }
    }
    
    return false;
}