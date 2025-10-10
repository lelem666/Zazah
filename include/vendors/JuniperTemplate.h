#pragma once
#include "../VendorTemplate.h"

class JuniperTemplate : public VendorTemplate {
public:
    JuniperTemplate() : VendorTemplate(VendorType::JUNIPER) {}
    ~JuniperTemplate() override = default;

    // Implémentation des méthodes virtuelles
    std::string generateBasicConfig(const NetworkDevice& device) override;
    std::string generateInterfaceConfig(const Interface& interface) override;
    std::string generateVLANConfig(const VLAN& vlan) override;
    std::string generateRoutingConfig(const RoutingEntry& route) override;
    std::string generateFullConfig(const NetworkDevice& device) override;

    // Validation spécifique Juniper
    bool validateHostname(const std::string& hostname) override;
    bool validateInterfaceName(const std::string& interface_name) override;

    // Informations du vendor
    std::string getVendorName() const override { return "Juniper"; }
    std::string getConfigFileExtension() const override { return ".conf"; }

    // Méthodes spécifiques Juniper
    std::string generateJunosConfig(const NetworkDevice& device);
    std::string generateEXConfig(const NetworkDevice& device);
    std::string generateSRXConfig(const NetworkDevice& device);
    
    // Configuration avancée Juniper
    std::string generateVLANSwitchingConfig(const NetworkDevice& device);
    std::string generateRoutingInstanceConfig(const std::string& instance_name,
                                            const std::vector<RoutingEntry>& routes);
    std::string generateFirewallFilterConfig(const std::string& filter_name);
    std::string generateLAGConfig(const std::vector<Interface>& interfaces, 
                                const std::string& lag_name);

private:
    std::string generateJuniperHeader(const NetworkDevice& device);
    std::string generateJuniperFooter();
    std::string formatJuniperInterface(const Interface& interface);
    std::string getJuniperInterfaceHierarchy(const std::string& interface_name);
    bool isValidJuniperInterfaceName(const std::string& name);
    std::string indentJuniperConfig(const std::string& config, int level = 1);
};