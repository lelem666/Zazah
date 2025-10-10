#include "VendorTemplate.h"
#include "vendors/CiscoTemplate.h"
#include "vendors/JuniperTemplate.h"
#include "vendors/HuaweiTemplate.h"
#include <regex>
#include <chrono>
#include <iomanip>
#include <sstream>

bool VendorTemplate::validateIPAddress(const std::string& ip_address) {
    return isValidIPv4(ip_address);
}

bool VendorTemplate::validateVLANID(int vlan_id) {
    return vlan_id >= 1 && vlan_id <= 4094;
}

std::string VendorTemplate::formatComment(const std::string& comment) const {
    // Format de commentaire par défaut (peut être surchargé par les classes dérivées)
    return "! " + comment;
}

std::string VendorTemplate::getCurrentTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

bool VendorTemplate::isValidIPv4(const std::string& ip) const {
    std::regex ip_regex(R"(^(?:(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.){3}(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$)");
    return std::regex_match(ip, ip_regex);
}

bool VendorTemplate::isValidSubnetMask(const std::string& mask) const {
    if (!isValidIPv4(mask)) {
        return false;
    }
    
    // Vérifier que c'est un masque de sous-réseau valide
    std::regex mask_parts(R"((\d+)\.(\d+)\.(\d+)\.(\d+))");
    std::smatch matches;
    
    if (std::regex_match(mask, matches, mask_parts)) {
        uint32_t mask_value = 0;
        for (int i = 1; i <= 4; ++i) {
            mask_value = (mask_value << 8) | std::stoi(matches[i].str());
        }
        
        // Vérifier que les bits sont contigus (pas de trous dans le masque)
        uint32_t inverted = ~mask_value;
        return (inverted & (inverted + 1)) == 0;
    }
    
    return false;
}

// Factory implementation
std::unique_ptr<VendorTemplate> VendorTemplateFactory::createTemplate(VendorType vendor) {
    switch (vendor) {
        case VendorType::CISCO:
            return std::make_unique<CiscoTemplate>();
        case VendorType::JUNIPER:
            return std::make_unique<JuniperTemplate>();
        case VendorType::HUAWEI:
            return std::make_unique<HuaweiTemplate>();
        case VendorType::ARISTA:
            // Pour l'instant, utiliser le template Cisco (compatible)
            return std::make_unique<CiscoTemplate>();
        case VendorType::GENERIC:
            // Utiliser un template de base (Cisco par défaut)
            return std::make_unique<CiscoTemplate>();
        default:
            throw std::invalid_argument("Type de vendor non supporté");
    }
}

std::vector<VendorType> VendorTemplateFactory::getSupportedVendors() {
    return {
        VendorType::CISCO,
        VendorType::JUNIPER,
        VendorType::HUAWEI,
        VendorType::ARISTA,
        VendorType::GENERIC
    };
}