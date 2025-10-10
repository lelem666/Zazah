#pragma once
#include "../VendorTemplate.h"

class HuaweiTemplate : public VendorTemplate {
public:
    HuaweiTemplate() : VendorTemplate(VendorType::HUAWEI) {}
    ~HuaweiTemplate() override = default;

    // Implémentation des méthodes virtuelles
    std::string generateBasicConfig(const NetworkDevice& device) override;
    std::string generateInterfaceConfig(const Interface& interface) override;
    std::string generateVLANConfig(const VLAN& vlan) override;
    std::string generateRoutingConfig(const RoutingEntry& route) override;
    std::string generateFullConfig(const NetworkDevice& device) override;

    // Validation spécifique Huawei
    bool validateHostname(const std::string& hostname) override;
    bool validateInterfaceName(const std::string& interface_name) override;

    // Informations du vendor
    std::string getVendorName() const override { return "Huawei"; }
    std::string getConfigFileExtension() const override { return ".cfg"; }

    // Méthodes spécifiques Huawei
    std::string generateVRPConfig(const NetworkDevice& device);
    std::string generateCloudEngineConfig(const NetworkDevice& device);
    
    // Configuration avancée Huawei
    std::string generateVLANIFConfig(const VLAN& vlan, const std::string& ip_address = "");
    std::string generateEthTrunkConfig(const std::vector<Interface>& interfaces, 
                                     int trunk_id);
    std::string generateVRRPConfig(const Interface& interface, int vrid,
                                  const std::string& virtual_ip);
    std::string generateSTACKConfig(const std::vector<int>& member_ids);

private:
    std::string generateHuaweiHeader(const NetworkDevice& device);
    std::string generateHuaweiFooter();
    std::string formatHuaweiInterface(const Interface& interface);
    std::string getHuaweiInterfaceType(const std::string& interface_name);
    bool isValidHuaweiInterfaceName(const std::string& name);
};