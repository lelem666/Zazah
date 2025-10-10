#pragma once
#include "../VendorTemplate.h"

class CiscoTemplate : public VendorTemplate {
public:
    CiscoTemplate() : VendorTemplate(VendorType::CISCO) {}
    ~CiscoTemplate() override = default;

    // Implémentation des méthodes virtuelles
    std::string generateBasicConfig(const NetworkDevice& device) override;
    std::string generateInterfaceConfig(const Interface& interface) override;
    std::string generateVLANConfig(const VLAN& vlan) override;
    std::string generateRoutingConfig(const RoutingEntry& route) override;
    std::string generateFullConfig(const NetworkDevice& device) override;

    // Validation spécifique Cisco
    bool validateHostname(const std::string& hostname) override;
    bool validateInterfaceName(const std::string& interface_name) override;

    // Informations du vendor
    std::string getVendorName() const override { return "Cisco"; }
    std::string getConfigFileExtension() const override { return ".cfg"; }

    // Méthodes spécifiques Cisco
    std::string generateIOSConfig(const NetworkDevice& device);
    std::string generateNXOSConfig(const NetworkDevice& device);
    std::string generateEOSConfig(const NetworkDevice& device);
    
    // Configuration avancée Cisco
    std::string generateVTPConfig(const NetworkDevice& device);
    std::string generateSpanningTreeConfig(const NetworkDevice& device);
    std::string generateEtherChannelConfig(const std::vector<Interface>& interfaces);
    std::string generateHSRPConfig(const Interface& interface, int group_id, 
                                  const std::string& virtual_ip);

private:
    std::string generateCiscoHeader(const NetworkDevice& device);
    std::string generateCiscoFooter();
    std::string formatCiscoInterface(const Interface& interface);
    std::string getCiscoInterfaceType(const std::string& interface_name);
    bool isValidCiscoInterfaceName(const std::string& name);
};