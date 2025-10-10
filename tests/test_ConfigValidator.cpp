#include <gtest/gtest.h>
#include "ConfigValidator.h"
#include "NetworkDevice.h"
#include <algorithm>

class ConfigValidatorTest : public ::testing::Test {
protected:
    void SetUp() override {
        validator = std::make_unique<ConfigValidator>(ValidationLevel::ADVANCED);
        device = std::make_unique<NetworkDevice>("TEST-SW-01", DeviceType::SWITCH, VendorType::CISCO);
    }

    std::unique_ptr<ConfigValidator> validator;
    std::unique_ptr<NetworkDevice> device;
};

TEST_F(ConfigValidatorTest, ValidDevicePassesValidation) {
    device->setManagementIP("192.168.1.10");
    
    Interface interface;
    interface.name = "GigabitEthernet0/1";
    interface.ip_address = "192.168.1.1";
    interface.subnet_mask = "255.255.255.0";
    interface.enabled = true;
    device->addInterface(interface);
    
    VLAN vlan = {10, "USERS", "User VLAN"};
    device->addVLAN(vlan);
    
    ValidationResult result = validator->validateDevice(*device);
    
    EXPECT_TRUE(result.is_valid);
    EXPECT_TRUE(result.errors.empty());
}

TEST_F(ConfigValidatorTest, InvalidIPAddressFailsValidation) {
    Interface interface;
    interface.name = "GigabitEthernet0/1";
    interface.ip_address = "999.999.999.999"; // IP invalide
    device->addInterface(interface);
    
    ValidationResult result = validator->validateDevice(*device);
    
    EXPECT_FALSE(result.is_valid);
    EXPECT_FALSE(result.errors.empty());
    
    bool found_ip_error = false;
    for (const auto& error : result.errors) {
        if (error.message.find("Adresse IP invalide") != std::string::npos) {
            found_ip_error = true;
            break;
        }
    }
    EXPECT_TRUE(found_ip_error);
}

TEST_F(ConfigValidatorTest, DuplicateVLANsFailValidation) {
    VLAN vlan1 = {10, "USERS", "User VLAN"};
    VLAN vlan2 = {10, "STAFF", "Staff VLAN"};
    
    device->addVLAN(vlan1);
    device->addVLAN(vlan2);
    
    ValidationResult result = validator->validateDevice(*device);
    
    EXPECT_FALSE(result.is_valid);
    EXPECT_FALSE(result.errors.empty());
}

TEST_F(ConfigValidatorTest, InvalidVLANIDFailsValidation) {
    VLAN vlan = {5000, "INVALID", "Invalid VLAN"}; // VLAN ID > 4094
    device->addVLAN(vlan);
    
    ValidationResult result = validator->validateDevice(*device);
    
    EXPECT_FALSE(result.is_valid);
    EXPECT_FALSE(result.errors.empty());
}

TEST_F(ConfigValidatorTest, DuplicateInterfacesFailValidation) {
    Interface interface1;
    interface1.name = "GigabitEthernet0/1";
    interface1.ip_address = "192.168.1.1";
    
    Interface interface2;
    interface2.name = "GigabitEthernet0/1";
    interface2.ip_address = "192.168.1.2";
    
    device->addInterface(interface1);
    device->addInterface(interface2);
    
    ValidationResult result = validator->validateInterfaces(device->getInterfaces());
    
    // Note: Les interfaces dupliquées sont remplacées dans NetworkDevice,
    // donc on teste avec une liste manuelle
    std::vector<Interface> interfaces = {interface1, interface2};
    result = validator->validateInterfaces(interfaces);
    
    EXPECT_FALSE(result.is_valid);
}

TEST_F(ConfigValidatorTest, ValidationResultAddError) {
    ValidationResult result;
    
    result.addError("Test error message", "syntax", 10, "test line");
    
    EXPECT_FALSE(result.is_valid);
    EXPECT_EQ(result.errors.size(), 1);
    EXPECT_EQ(result.errors[0].message, "Test error message");
    EXPECT_EQ(result.errors[0].category, "syntax");
    EXPECT_EQ(result.errors[0].line_number, 10);
    EXPECT_EQ(result.errors[0].severity, "error");
}

TEST_F(ConfigValidatorTest, ValidationResultAddWarning) {
    ValidationResult result;
    
    result.addWarning("Test warning message", "logic", 5, "test line");
    
    EXPECT_TRUE(result.is_valid); // Les warnings ne rendent pas invalide
    EXPECT_EQ(result.warnings.size(), 1);
    EXPECT_EQ(result.warnings[0].message, "Test warning message");
    EXPECT_EQ(result.warnings[0].category, "logic");
    EXPECT_EQ(result.warnings[0].severity, "warning");
}

TEST_F(ConfigValidatorTest, EnableDisableRules) {
    validator->disableRule("validate_ip_addresses");
    
    Interface interface;
    interface.name = "GigabitEthernet0/1";
    interface.ip_address = "999.999.999.999"; // IP invalide
    device->addInterface(interface);
    
    ValidationResult result = validator->validateDevice(*device);
    
    // Avec la règle désactivée, l'IP invalide ne devrait pas générer d'erreur
    bool found_ip_error = false;
    for (const auto& error : result.errors) {
        if (error.message.find("Adresse IP invalide") != std::string::npos) {
            found_ip_error = true;
            break;
        }
    }
    EXPECT_FALSE(found_ip_error);
    
    // Réactiver la règle
    validator->enableRule("validate_ip_addresses");
    result = validator->validateDevice(*device);
    
    found_ip_error = false;
    for (const auto& error : result.errors) {
        if (error.message.find("Adresse IP invalide") != std::string::npos) {
            found_ip_error = true;
            break;
        }
    }
    EXPECT_TRUE(found_ip_error);
}

TEST_F(ConfigValidatorTest, GetValidationReport) {
    Interface interface;
    interface.name = "GigabitEthernet0/1";
    interface.ip_address = "999.999.999.999"; // IP invalide
    device->addInterface(interface);
    
    ValidationResult result = validator->validateDevice(*device);
    std::string report = validator->getValidationReport(result);
    
    EXPECT_FALSE(report.empty());
    EXPECT_NE(report.find("RAPPORT DE VALIDATION"), std::string::npos);
    EXPECT_NE(report.find("ERREURS"), std::string::npos);
}

TEST_F(ConfigValidatorTest, AvailableRules) {
    auto rules = validator->getAvailableRules();
    
    EXPECT_FALSE(rules.empty());
    EXPECT_NE(std::find(rules.begin(), rules.end(), "validate_ip_addresses"), rules.end());
    EXPECT_NE(std::find(rules.begin(), rules.end(), "validate_vlan_ids"), rules.end());
    EXPECT_NE(std::find(rules.begin(), rules.end(), "validate_interface_names"), rules.end());
}