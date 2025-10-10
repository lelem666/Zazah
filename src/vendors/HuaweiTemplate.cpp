#include "vendors/HuaweiTemplate.h"
#include <sstream>
#include <regex>
#include <algorithm>

std::string HuaweiTemplate::generateBasicConfig(const NetworkDevice& device) {
    std::stringstream config;
    
    config << generateHuaweiHeader(device);
    config << "\n";
    
    // Configuration système de base
    config << "sysname " << device.getHostname() << "\n";
    config << "#\n";
    
    // Configuration du domaine et DNS
    config << "ip domain-name example.com\n";
    config << "dns resolve\n";
    config << "dns server 8.8.8.8\n";
    config << "dns server 8.8.4.4\n";
    config << "#\n";
    
    // Configuration de base de sécurité
    config << "aaa\n";
    config << " authentication-scheme default\n";
    config << " authorization-scheme default\n";
    config << " accounting-scheme default\n";
    config << " domain default\n";
    config << " domain default_admin\n";
    config << "#\n";
    
    // Configuration SSH
    config << "ssh server enable\n";
    config << "stelnet server enable\n";
    config << "#\n";
    
    return config.str();
}

std::string HuaweiTemplate::generateInterfaceConfig(const Interface& interface) {
    std::stringstream config;
    
    config << "#\n";
    config << "interface " << interface.name << "\n";
    
    if (!interface.description.empty()) {
        config << " description " << interface.description << "\n";
    }
    
    // Configuration IP
    if (!interface.ip_address.empty()) {
        config << " ip address " << interface.ip_address;
        if (!interface.subnet_mask.empty()) {
            config << " " << interface.subnet_mask;
        } else {
            config << " 255.255.255.0";
        }
        config << "\n";
    }
    
    // Configuration VLAN pour les switches
    if (interface.vlan_id > 0) {
        if (interface.access_mode == "access") {
            config << " port link-type access\n";
            config << " port default vlan " << interface.vlan_id << "\n";
        } else if (interface.access_mode == "trunk") {
            config << " port link-type trunk\n";
            if (!interface.allowed_vlans.empty()) {
                config << " port trunk allow-pass vlan ";
                for (size_t i = 0; i < interface.allowed_vlans.size(); ++i) {
                    if (i > 0) config << " ";
                    config << interface.allowed_vlans[i];
                }
                config << "\n";
            }
        }
    }
    
    if (!interface.enabled) {
        config << " shutdown\n";
    } else {
        config << " undo shutdown\n";
    }
    
    config << "#\n";
    
    return config.str();
}

std::string HuaweiTemplate::generateVLANConfig(const VLAN& vlan) {
    std::stringstream config;
    
    config << "#\n";
    config << "vlan batch " << vlan.id << "\n";
    config << "#\n";
    config << "vlan " << vlan.id << "\n";
    
    if (!vlan.name.empty()) {
        config << " name " << vlan.name << "\n";
    }
    
    if (!vlan.description.empty()) {
        config << " description " << vlan.description << "\n";
    }
    
    config << "#\n";
    
    return config.str();
}

std::string HuaweiTemplate::generateRoutingConfig(const RoutingEntry& route) {
    std::stringstream config;
    
    config << "ip route-static " << route.network << " " << route.next_hop;
    
    if (route.metric > 1) {
        config << " preference " << route.metric;
    }
    
    config << "\n";
    
    return config.str();
}

std::string HuaweiTemplate::generateFullConfig(const NetworkDevice& device) {
    std::stringstream config;
    
    // En-tête et configuration de base
    config << generateBasicConfig(device);
    
    // VLANs
    if (!device.getVLANs().empty()) {
        config << "# Configuration des VLANs\n";
        
        // Créer tous les VLANs en batch d'abord
        config << "vlan batch ";
        for (size_t i = 0; i < device.getVLANs().size(); ++i) {
            if (i > 0) config << " ";
            config << device.getVLANs()[i].id;
        }
        config << "\n#\n";
        
        // Configuration individuelle des VLANs
        for (const auto& vlan : device.getVLANs()) {
            config << "vlan " << vlan.id << "\n";
            if (!vlan.name.empty()) {
                config << " name " << vlan.name << "\n";
            }
            if (!vlan.description.empty()) {
                config << " description " << vlan.description << "\n";
            }
            config << "#\n";
        }
    }
    
    // Interfaces
    if (!device.getInterfaces().empty()) {
        config << "# Configuration des interfaces\n";
        for (const auto& interface : device.getInterfaces()) {
            config << generateInterfaceConfig(interface);
        }
    }
    
    // Routage
    if (!device.getRoutes().empty()) {
        config << "# Configuration du routage\n";
        for (const auto& route : device.getRoutes()) {
            config << generateRoutingConfig(route);
        }
        config << "#\n";
    }
    
    // Configuration spécifique selon le type d'équipement
    switch (device.getDeviceType()) {
        case DeviceType::SWITCH:
            config << "# Configuration switch\n";
            config << "stp enable\n";
            config << "stp mode rstp\n";
            config << "#\n";
            break;
        case DeviceType::ROUTER:
            config << "# Configuration routeur\n";
            config << "ip forwarding enable\n";
            config << "#\n";
            break;
        default:
            break;
    }
    
    config << generateHuaweiFooter();
    
    return config.str();
}

bool HuaweiTemplate::validateHostname(const std::string& hostname) {
    // Règles Huawei pour les noms système
    if (hostname.empty() || hostname.length() > 246) {
        return false;
    }
    
    // Doit commencer par une lettre ou un chiffre
    if (!std::isalnum(hostname[0])) {
        return false;
    }
    
    // Ne peut contenir que des lettres, chiffres, tirets et underscores
    std::regex hostname_regex("^[a-zA-Z0-9][a-zA-Z0-9_-]*$");
    return std::regex_match(hostname, hostname_regex);
}

bool HuaweiTemplate::validateInterfaceName(const std::string& interface_name) {
    return isValidHuaweiInterfaceName(interface_name);
}

std::string HuaweiTemplate::generateVRPConfig(const NetworkDevice& device) {
    // Configuration spécifique VRP (Versatile Routing Platform)
    std::stringstream config;
    
    config << "version 8.180\n";
    config << "#\n";
    
    config << generateFullConfig(device);
    
    // Configuration des services VRP
    config << "# Services VRP\n";
    config << "snmp-agent\n";
    config << "snmp-agent local-engineid 800007DB03000000000000\n";
    config << "snmp-agent community read cipher %^%#*K'Ko\\*Nt\"\"4%^%#\n";
    config << "#\n";
    
    return config.str();
}

std::string HuaweiTemplate::generateCloudEngineConfig(const NetworkDevice& device) {
    // Configuration spécifique CloudEngine
    std::stringstream config;
    
    config << "version 8.150\n";
    config << "#\n";
    
    config << generateFullConfig(device);
    
    // Configuration spécifique CloudEngine
    config << "# Configuration CloudEngine\n";
    config << "stack\n";
    config << " stack enable\n";
    config << "#\n";
    
    return config.str();
}

std::string HuaweiTemplate::generateVLANIFConfig(const VLAN& vlan, const std::string& ip_address) {
    std::stringstream config;
    
    config << "#\n";
    config << "interface Vlanif" << vlan.id << "\n";
    
    if (!vlan.description.empty()) {
        config << " description " << vlan.description << "\n";
    }
    
    if (!ip_address.empty()) {
        config << " ip address " << ip_address << " 255.255.255.0\n";
    }
    
    config << " undo shutdown\n";
    config << "#\n";
    
    return config.str();
}

std::string HuaweiTemplate::generateEthTrunkConfig(const std::vector<Interface>& interfaces, int trunk_id) {
    std::stringstream config;
    
    if (interfaces.size() < 2) {
        return "";
    }
    
    config << "# Configuration Eth-Trunk\n";
    
    // Configuration du trunk
    config << "interface Eth-Trunk" << trunk_id << "\n";
    config << " port link-type trunk\n";
    config << " mode lacp-static\n";
    config << " undo shutdown\n";
    config << "#\n";
    
    // Configuration des interfaces membres
    for (const auto& interface : interfaces) {
        config << "interface " << interface.name << "\n";
        config << " eth-trunk " << trunk_id << "\n";
        config << "#\n";
    }
    
    return config.str();
}

std::string HuaweiTemplate::generateVRRPConfig(const Interface& interface, int vrid,
                                             const std::string& virtual_ip) {
    std::stringstream config;
    
    config << "interface " << interface.name << "\n";
    config << " vrrp vrid " << vrid << " virtual-ip " << virtual_ip << "\n";
    config << " vrrp vrid " << vrid << " priority 120\n";
    config << " vrrp vrid " << vrid << " preempt-mode timer delay 20\n";
    config << " vrrp vrid " << vrid << " track interface " << interface.name << " reduced 30\n";
    config << "#\n";
    
    return config.str();
}

std::string HuaweiTemplate::generateSTACKConfig(const std::vector<int>& member_ids) {
    std::stringstream config;
    
    config << "# Configuration Stack\n";
    config << "stack\n";
    config << " stack enable\n";
    
    for (int member_id : member_ids) {
        config << " stack member " << member_id << " priority 100\n";
    }
    
    config << "#\n";
    
    return config.str();
}

// Méthodes privées

std::string HuaweiTemplate::generateHuaweiHeader(const NetworkDevice& device) {
    std::stringstream header;
    
    header << formatComment("Configuration générée automatiquement") << "\n";
    header << formatComment("Équipement: " + device.getHostname()) << "\n";
    header << formatComment("Type: " + device.getDeviceTypeString()) << "\n";
    header << formatComment("Vendor: " + device.getVendorTypeString()) << "\n";
    header << formatComment("Date: " + getCurrentTimestamp()) << "\n";
    
    return header.str();
}

std::string HuaweiTemplate::generateHuaweiFooter() {
    std::stringstream footer;
    
    footer << "#\n";
    footer << "# Fin de configuration\n";
    footer << "return\n";
    
    return footer.str();
}


std::string HuaweiTemplate::formatHuaweiInterface(const Interface& interface) {
    return generateInterfaceConfig(interface);
}

std::string HuaweiTemplate::getHuaweiInterfaceType(const std::string& interface_name) {
    if (interface_name.find("GigabitEthernet") == 0) {
        return "GigabitEthernet";
    } else if (interface_name.find("10GE") == 0) {
        return "10GE";
    } else if (interface_name.find("25GE") == 0) {
        return "25GE";
    } else if (interface_name.find("40GE") == 0) {
        return "40GE";
    } else if (interface_name.find("100GE") == 0) {
        return "100GE";
    } else if (interface_name.find("Ethernet") == 0) {
        return "Ethernet";
    } else if (interface_name.find("Vlanif") == 0) {
        return "Vlanif";
    } else if (interface_name.find("Eth-Trunk") == 0) {
        return "Eth-Trunk";
    } else if (interface_name.find("LoopBack") == 0) {
        return "LoopBack";
    }
    
    return "Unknown";
}

bool HuaweiTemplate::isValidHuaweiInterfaceName(const std::string& name) {
    // Expressions régulières pour les noms d'interface Huawei valides
    std::vector<std::regex> valid_patterns = {
        std::regex(R"(^GigabitEthernet\d+/\d+/\d+$)"),
        std::regex(R"(^10GE\d+/\d+/\d+$)"),
        std::regex(R"(^25GE\d+/\d+/\d+$)"),
        std::regex(R"(^40GE\d+/\d+/\d+$)"),
        std::regex(R"(^100GE\d+/\d+/\d+$)"),
        std::regex(R"(^Ethernet\d+/\d+/\d+$)"),
        std::regex(R"(^Vlanif\d+$)"),
        std::regex(R"(^Eth-Trunk\d+$)"),
        std::regex(R"(^LoopBack\d+$)"),
        std::regex(R"(^MEth\d+/\d+/\d+$)"),
        std::regex(R"(^NULL0$)")
    };
    
    for (const auto& pattern : valid_patterns) {
        if (std::regex_match(name, pattern)) {
            return true;
        }
    }
    
    return false;
}