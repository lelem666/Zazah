#include <gtest/gtest.h>
#include "VendorTemplate.h"
#include "vendors/CiscoTemplate.h"
#include "vendors/JuniperTemplate.h"
#include "vendors/HuaweiTemplate.h"
#include <algorithm>

class VendorTemplateTest : public ::testing::Test {
protected:
    void SetUp() override {
        cisco_template = std::make_unique<CiscoTemplate>();
        juniper_template = std::make_unique<JuniperTemplate>();
        huawei_template = std::make_unique<HuaweiTemplate>();
    }

    std::unique_ptr<CiscoTemplate> cisco_template;
    std::unique_ptr<JuniperTemplate> juniper_template;
    std::unique_ptr<HuaweiTemplate> huawei_template;
};

TEST_F(VendorTemplateTest, CiscoTemplateBasicProperties) {
    EXPECT_EQ(cisco_template->getVendorType(), VendorType::CISCO);
    EXPECT_EQ(cisco_template->getVendorName(), "Cisco");
    EXPECT_EQ(cisco_template->getConfigFileExtension(), ".cfg");
}

TEST_F(VendorTemplateTest, JuniperTemplateBasicProperties) {
    EXPECT_EQ(juniper_template->getVendorType(), VendorType::JUNIPER);
    EXPECT_EQ(juniper_template->getVendorName(), "Juniper");
    EXPECT_EQ(juniper_template->getConfigFileExtension(), ".conf");
}

TEST_F(VendorTemplateTest, HuaweiTemplateBasicProperties) {
    EXPECT_EQ(huawei_template->getVendorType(), VendorType::HUAWEI);
    EXPECT_EQ(huawei_template->getVendorName(), "Huawei");
    EXPECT_EQ(huawei_template->getConfigFileExtension(), ".cfg");
}

TEST_F(VendorTemplateTest, ValidateIPAddress) {
    EXPECT_TRUE(cisco_template->validateIPAddress("192.168.1.1"));
    EXPECT_TRUE(cisco_template->validateIPAddress("10.0.0.1"));
    EXPECT_TRUE(cisco_template->validateIPAddress("172.16.0.1"));
    
    EXPECT_FALSE(cisco_template->validateIPAddress("999.999.999.999"));
    EXPECT_FALSE(cisco_template->validateIPAddress("192.168.1"));
    EXPECT_FALSE(cisco_template->validateIPAddress("not.an.ip.address"));
    EXPECT_FALSE(cisco_template->validateIPAddress(""));
}

TEST_F(VendorTemplateTest, ValidateVLANID) {
    EXPECT_TRUE(cisco_template->validateVLANID(1));
    EXPECT_TRUE(cisco_template->validateVLANID(100));
    EXPECT_TRUE(cisco_template->validateVLANID(4094));
    
    EXPECT_FALSE(cisco_template->validateVLANID(0));
    EXPECT_FALSE(cisco_template->validateVLANID(4095));
    EXPECT_FALSE(cisco_template->validateVLANID(5000));
    EXPECT_FALSE(cisco_template->validateVLANID(-1));
}

TEST_F(VendorTemplateTest, CiscoHostnameValidation) {
    EXPECT_TRUE(cisco_template->validateHostname("SW-01"));
    EXPECT_TRUE(cisco_template->validateHostname("Router1"));
    EXPECT_TRUE(cisco_template->validateHostname("Test-Device-123"));
    EXPECT_TRUE(cisco_template->validateHostname("A"));
    
    EXPECT_FALSE(cisco_template->validateHostname(""));
    EXPECT_FALSE(cisco_template->validateHostname("-invalid"));
    EXPECT_FALSE(cisco_template->validateHostname("invalid-"));
    EXPECT_FALSE(cisco_template->validateHostname("invalid space"));
    
    // Nom trop long (> 63 caractères)
    std::string long_name(64, 'a');
    EXPECT_FALSE(cisco_template->validateHostname(long_name));
}

TEST_F(VendorTemplateTest, CiscoInterfaceNameValidation) {
    EXPECT_TRUE(cisco_template->validateInterfaceName("GigabitEthernet0/1"));
    EXPECT_TRUE(cisco_template->validateInterfaceName("FastEthernet0/1"));
    EXPECT_TRUE(cisco_template->validateInterfaceName("Ethernet0/1"));
    EXPECT_TRUE(cisco_template->validateInterfaceName("Serial0/0/0"));
    EXPECT_TRUE(cisco_template->validateInterfaceName("Loopback0"));
    EXPECT_TRUE(cisco_template->validateInterfaceName("Vlan10"));
    EXPECT_TRUE(cisco_template->validateInterfaceName("Port-channel1"));
    
    EXPECT_FALSE(cisco_template->validateInterfaceName("InvalidInterface"));
    EXPECT_FALSE(cisco_template->validateInterfaceName("GigabitEthernet"));
    EXPECT_FALSE(cisco_template->validateInterfaceName(""));
}

TEST_F(VendorTemplateTest, JuniperHostnameValidation) {
    EXPECT_TRUE(juniper_template->validateHostname("sw-01"));
    EXPECT_TRUE(juniper_template->validateHostname("Router_1"));
    EXPECT_TRUE(juniper_template->validateHostname("Test-Device_123"));
    
    EXPECT_FALSE(juniper_template->validateHostname(""));
    EXPECT_FALSE(juniper_template->validateHostname("1invalid")); // Doit commencer par une lettre
    EXPECT_FALSE(juniper_template->validateHostname("invalid space"));
}

TEST_F(VendorTemplateTest, JuniperInterfaceNameValidation) {
    EXPECT_TRUE(juniper_template->validateInterfaceName("ge-0/0/0"));
    EXPECT_TRUE(juniper_template->validateInterfaceName("fe-0/0/0"));
    EXPECT_TRUE(juniper_template->validateInterfaceName("xe-0/0/0"));
    EXPECT_TRUE(juniper_template->validateInterfaceName("ae0"));
    EXPECT_TRUE(juniper_template->validateInterfaceName("lo0"));
    
    // Formats Cisco acceptés pour conversion
    EXPECT_TRUE(juniper_template->validateInterfaceName("GigabitEthernet0/1"));
    EXPECT_TRUE(juniper_template->validateInterfaceName("FastEthernet0/1"));
    
    EXPECT_FALSE(juniper_template->validateInterfaceName("InvalidInterface"));
    EXPECT_FALSE(juniper_template->validateInterfaceName(""));
}

TEST_F(VendorTemplateTest, HuaweiHostnameValidation) {
    EXPECT_TRUE(huawei_template->validateHostname("SW-01"));
    EXPECT_TRUE(huawei_template->validateHostname("Router_1"));
    EXPECT_TRUE(huawei_template->validateHostname("Test-Device_123"));
    EXPECT_TRUE(huawei_template->validateHostname("1Device")); // Peut commencer par un chiffre
    
    EXPECT_FALSE(huawei_template->validateHostname(""));
    EXPECT_FALSE(huawei_template->validateHostname("_invalid")); // Ne peut pas commencer par _
    EXPECT_FALSE(huawei_template->validateHostname("invalid space"));
    
    // Nom trop long (> 246 caractères)
    std::string long_name(247, 'a');
    EXPECT_FALSE(huawei_template->validateHostname(long_name));
}

TEST_F(VendorTemplateTest, HuaweiInterfaceNameValidation) {
    EXPECT_TRUE(huawei_template->validateInterfaceName("GigabitEthernet0/0/1"));
    EXPECT_TRUE(huawei_template->validateInterfaceName("10GE0/0/1"));
    EXPECT_TRUE(huawei_template->validateInterfaceName("25GE0/0/1"));
    EXPECT_TRUE(huawei_template->validateInterfaceName("40GE0/0/1"));
    EXPECT_TRUE(huawei_template->validateInterfaceName("100GE0/0/1"));
    EXPECT_TRUE(huawei_template->validateInterfaceName("Vlanif10"));
    EXPECT_TRUE(huawei_template->validateInterfaceName("Eth-Trunk1"));
    EXPECT_TRUE(huawei_template->validateInterfaceName("LoopBack0"));
    EXPECT_TRUE(huawei_template->validateInterfaceName("NULL0"));
    
    EXPECT_FALSE(huawei_template->validateInterfaceName("InvalidInterface"));
    EXPECT_FALSE(huawei_template->validateInterfaceName(""));
}

TEST_F(VendorTemplateTest, GenerateBasicConfig) {
    NetworkDevice device("TEST-SW-01", DeviceType::SWITCH, VendorType::CISCO);
    device.setManagementIP("192.168.1.10");
    
    std::string cisco_config = cisco_template->generateBasicConfig(device);
    EXPECT_FALSE(cisco_config.empty());
    EXPECT_NE(cisco_config.find("hostname TEST-SW-01"), std::string::npos);
    
    std::string juniper_config = juniper_template->generateBasicConfig(device);
    EXPECT_FALSE(juniper_config.empty());
    EXPECT_NE(juniper_config.find("host-name TEST-SW-01"), std::string::npos);
    
    std::string huawei_config = huawei_template->generateBasicConfig(device);
    EXPECT_FALSE(huawei_config.empty());
    EXPECT_NE(huawei_config.find("sysname TEST-SW-01"), std::string::npos);
}

TEST_F(VendorTemplateTest, GenerateInterfaceConfig) {
    Interface interface;
    interface.name = "GigabitEthernet0/1";
    interface.description = "Test interface";
    interface.ip_address = "192.168.1.1";
    interface.subnet_mask = "255.255.255.0";
    interface.enabled = true;
    
    std::string cisco_config = cisco_template->generateInterfaceConfig(interface);
    EXPECT_FALSE(cisco_config.empty());
    EXPECT_NE(cisco_config.find("interface GigabitEthernet0/1"), std::string::npos);
    EXPECT_NE(cisco_config.find("description Test interface"), std::string::npos);
    EXPECT_NE(cisco_config.find("ip address 192.168.1.1 255.255.255.0"), std::string::npos);
    
    std::string juniper_config = juniper_template->generateInterfaceConfig(interface);
    EXPECT_FALSE(juniper_config.empty());
    
    std::string huawei_config = huawei_template->generateInterfaceConfig(interface);
    EXPECT_FALSE(huawei_config.empty());
    EXPECT_NE(huawei_config.find("interface GigabitEthernet0/1"), std::string::npos);
}

TEST_F(VendorTemplateTest, GenerateVLANConfig) {
    VLAN vlan = {10, "USERS", "User VLAN"};
    
    std::string cisco_config = cisco_template->generateVLANConfig(vlan);
    EXPECT_FALSE(cisco_config.empty());
    EXPECT_NE(cisco_config.find("vlan 10"), std::string::npos);
    EXPECT_NE(cisco_config.find("name USERS"), std::string::npos);
    
    std::string juniper_config = juniper_template->generateVLANConfig(vlan);
    EXPECT_FALSE(juniper_config.empty());
    
    std::string huawei_config = huawei_template->generateVLANConfig(vlan);
    EXPECT_FALSE(huawei_config.empty());
    EXPECT_NE(huawei_config.find("vlan 10"), std::string::npos);
}

TEST_F(VendorTemplateTest, VendorTemplateFactory) {
    auto cisco = VendorTemplateFactory::createTemplate(VendorType::CISCO);
    EXPECT_NE(cisco, nullptr);
    EXPECT_EQ(cisco->getVendorType(), VendorType::CISCO);
    
    auto juniper = VendorTemplateFactory::createTemplate(VendorType::JUNIPER);
    EXPECT_NE(juniper, nullptr);
    EXPECT_EQ(juniper->getVendorType(), VendorType::JUNIPER);
    
    auto huawei = VendorTemplateFactory::createTemplate(VendorType::HUAWEI);
    EXPECT_NE(huawei, nullptr);
    EXPECT_EQ(huawei->getVendorType(), VendorType::HUAWEI);
    
    auto supported_vendors = VendorTemplateFactory::getSupportedVendors();
    EXPECT_FALSE(supported_vendors.empty());
    EXPECT_NE(std::find(supported_vendors.begin(), supported_vendors.end(), VendorType::CISCO), supported_vendors.end());
    EXPECT_NE(std::find(supported_vendors.begin(), supported_vendors.end(), VendorType::JUNIPER), supported_vendors.end());
    EXPECT_NE(std::find(supported_vendors.begin(), supported_vendors.end(), VendorType::HUAWEI), supported_vendors.end());
}