#pragma once
#include "NetworkDevice.h"
#include <string>
#include <memory>

class VendorTemplate {
public:
    VendorTemplate(VendorType vendor) : vendor_type_(vendor) {}
    virtual ~VendorTemplate() = default;

    // Méthodes virtuelles pures pour la génération de configuration
    virtual std::string generateBasicConfig(const NetworkDevice& device) = 0;
    virtual std::string generateInterfaceConfig(const Interface& interface) = 0;
    virtual std::string generateVLANConfig(const VLAN& vlan) = 0;
    virtual std::string generateRoutingConfig(const RoutingEntry& route) = 0;
    virtual std::string generateFullConfig(const NetworkDevice& device) = 0;

    // Méthodes de validation spécifiques au vendor
    virtual bool validateHostname(const std::string& hostname) = 0;
    virtual bool validateInterfaceName(const std::string& interface_name) = 0;
    virtual bool validateIPAddress(const std::string& ip_address);
    virtual bool validateVLANID(int vlan_id);

    // Getters
    VendorType getVendorType() const { return vendor_type_; }
    virtual std::string getVendorName() const = 0;
    virtual std::string getConfigFileExtension() const = 0;

protected:
    VendorType vendor_type_;
    
    // Méthodes utilitaires communes
    std::string formatComment(const std::string& comment) const;
    std::string getCurrentTimestamp() const;
    bool isValidIPv4(const std::string& ip) const;
    bool isValidSubnetMask(const std::string& mask) const;
};

// Factory pour créer des templates de vendors
class VendorTemplateFactory {
public:
    static std::unique_ptr<VendorTemplate> createTemplate(VendorType vendor);
    static std::vector<VendorType> getSupportedVendors();
};