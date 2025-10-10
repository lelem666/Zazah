#include "NetworkDevice.h"
#include <algorithm>
#include <stdexcept>

NetworkDevice::NetworkDevice(const std::string& hostname, DeviceType type, VendorType vendor)
    : hostname_(hostname), device_type_(type), vendor_type_(vendor) {
    if (hostname.empty()) {
        throw std::invalid_argument("Le nom d'hôte ne peut pas être vide");
    }
}

void NetworkDevice::addInterface(const Interface& interface) {
    // Vérifier si l'interface existe déjà
    auto it = std::find_if(interfaces_.begin(), interfaces_.end(),
        [&interface](const Interface& existing) {
            return existing.name == interface.name;
        });
    
    if (it != interfaces_.end()) {
        // Remplacer l'interface existante
        *it = interface;
    } else {
        // Ajouter une nouvelle interface
        interfaces_.push_back(interface);
    }
}

void NetworkDevice::addVLAN(const VLAN& vlan) {
    // Vérifier si le VLAN existe déjà
    auto it = std::find_if(vlans_.begin(), vlans_.end(),
        [&vlan](const VLAN& existing) {
            return existing.id == vlan.id;
        });
    
    if (it != vlans_.end()) {
        // Remplacer le VLAN existant
        *it = vlan;
    } else {
        // Ajouter un nouveau VLAN
        vlans_.push_back(vlan);
    }
}

void NetworkDevice::addRoute(const RoutingEntry& route) {
    routes_.push_back(route);
}

void NetworkDevice::setGlobalConfig(const std::string& key, const std::string& value) {
    global_config_[key] = value;
}

std::string NetworkDevice::getDeviceTypeString() const {
    switch (device_type_) {
        case DeviceType::SWITCH:
            return "Switch";
        case DeviceType::ROUTER:
            return "Router";
        case DeviceType::FIREWALL:
            return "Firewall";
        case DeviceType::ACCESS_POINT:
            return "Access Point";
        default:
            return "Unknown";
    }
}

std::string NetworkDevice::getVendorTypeString() const {
    switch (vendor_type_) {
        case VendorType::CISCO:
            return "Cisco";
        case VendorType::JUNIPER:
            return "Juniper";
        case VendorType::HUAWEI:
            return "Huawei";
        case VendorType::ARISTA:
            return "Arista";
        case VendorType::GENERIC:
            return "Generic";
        default:
            return "Unknown";
    }
}