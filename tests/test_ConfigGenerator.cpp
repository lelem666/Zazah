#include <gtest/gtest.h>
#include "ConfigGenerator.h"
#include "NetworkDevice.h"
#include <fstream>

class ConfigGeneratorTest : public ::testing::Test {
protected:
    void SetUp() override {
        generator = std::make_unique<ConfigGenerator>();
        
        // Créer un équipement de test
        device = std::make_unique<NetworkDevice>("TEST-SW-01", DeviceType::SWITCH, VendorType::CISCO);
        device->setManagementIP("192.168.1.10");
        
        // Ajouter des VLANs
        device->addVLAN({10, "USERS", "VLAN des utilisateurs"});
        device->addVLAN({20, "SERVERS", "VLAN des serveurs"});
        
        // Ajouter des interfaces
        Interface interface1;
        interface1.name = "GigabitEthernet0/1";
        interface1.description = "Interface utilisateur";
        interface1.vlan_id = 10;
        interface1.access_mode = "access";
        interface1.enabled = true;
        device->addInterface(interface1);
        
        Interface interface2;
        interface2.name = "GigabitEthernet0/2";
        interface2.description = "Interface serveur";
        interface2.ip_address = "192.168.20.1";
        interface2.subnet_mask = "255.255.255.0";
        interface2.enabled = true;
        device->addInterface(interface2);
    }

    std::unique_ptr<ConfigGenerator> generator;
    std::unique_ptr<NetworkDevice> device;
};

TEST_F(ConfigGeneratorTest, GenerateBasicConfiguration) {
    GenerationOptions options;
    options.validate_config = false; // Désactiver la validation pour ce test simple
    
    GenerationResult result = generator->generateConfiguration(*device, options);
    
    EXPECT_TRUE(result.success);
    EXPECT_FALSE(result.configuration.empty());
    EXPECT_GT(result.generation_time.count(), 0);
}

TEST_F(ConfigGeneratorTest, GenerateConfigurationWithValidation) {
    GenerationOptions options;
    options.validate_config = true;
    options.validation_level = ValidationLevel::BASIC;
    
    GenerationResult result = generator->generateConfiguration(*device, options);
    
    EXPECT_TRUE(result.success);
    EXPECT_FALSE(result.configuration.empty());
    // La validation devrait être exécutée
    EXPECT_FALSE(result.validation_result.summary.empty());
}

TEST_F(ConfigGeneratorTest, GenerateConfigurationWithTimestamp) {
    GenerationOptions options;
    options.include_timestamp = true;
    options.validate_config = false;
    
    GenerationResult result = generator->generateConfiguration(*device, options);
    
    EXPECT_TRUE(result.success);
    EXPECT_FALSE(result.configuration.empty());
    // La configuration devrait contenir un timestamp
    EXPECT_NE(result.configuration.find("Configuration générée le"), std::string::npos);
}

TEST_F(ConfigGeneratorTest, GenerateBasicConfigByVendor) {
    std::string cisco_config = generator->generateBasicConfig(*device, VendorType::CISCO);
    EXPECT_FALSE(cisco_config.empty());
    EXPECT_NE(cisco_config.find("hostname TEST-SW-01"), std::string::npos);
    
    std::string juniper_config = generator->generateBasicConfig(*device, VendorType::JUNIPER);
    EXPECT_FALSE(juniper_config.empty());
    EXPECT_NE(juniper_config.find("host-name TEST-SW-01"), std::string::npos);
    
    std::string huawei_config = generator->generateBasicConfig(*device, VendorType::HUAWEI);
    EXPECT_FALSE(huawei_config.empty());
    EXPECT_NE(huawei_config.find("sysname TEST-SW-01"), std::string::npos);
}

TEST_F(ConfigGeneratorTest, GenerateInterfaceConfig) {
    std::string interface_config = generator->generateInterfaceConfig(*device, VendorType::CISCO);
    
    EXPECT_FALSE(interface_config.empty());
    EXPECT_NE(interface_config.find("interface GigabitEthernet0/1"), std::string::npos);
    EXPECT_NE(interface_config.find("interface GigabitEthernet0/2"), std::string::npos);
    EXPECT_NE(interface_config.find("description Interface utilisateur"), std::string::npos);
    EXPECT_NE(interface_config.find("description Interface serveur"), std::string::npos);
}

TEST_F(ConfigGeneratorTest, GenerateVLANConfig) {
    std::string vlan_config = generator->generateVLANConfig(*device, VendorType::CISCO);
    
    EXPECT_FALSE(vlan_config.empty());
    EXPECT_NE(vlan_config.find("vlan 10"), std::string::npos);
    EXPECT_NE(vlan_config.find("vlan 20"), std::string::npos);
    EXPECT_NE(vlan_config.find("name USERS"), std::string::npos);
    EXPECT_NE(vlan_config.find("name SERVERS"), std::string::npos);
}

TEST_F(ConfigGeneratorTest, GenerateSecurityConfig) {
    std::string cisco_security = generator->generateSecurityConfig(*device, VendorType::CISCO);
    EXPECT_FALSE(cisco_security.empty());
    EXPECT_NE(cisco_security.find("service password-encryption"), std::string::npos);
    
    std::string juniper_security = generator->generateSecurityConfig(*device, VendorType::JUNIPER);
    EXPECT_FALSE(juniper_security.empty());
    EXPECT_NE(juniper_security.find("ssh"), std::string::npos);
    
    std::string huawei_security = generator->generateSecurityConfig(*device, VendorType::HUAWEI);
    EXPECT_FALSE(huawei_security.empty());
    EXPECT_NE(huawei_security.find("ssh server enable"), std::string::npos);
}

TEST_F(ConfigGeneratorTest, BatchConfiguration) {
    // Créer plusieurs équipements
    std::vector<NetworkDevice> devices;
    
    NetworkDevice device1("SW-01", DeviceType::SWITCH, VendorType::CISCO);
    device1.addVLAN({10, "USERS", ""});
    devices.push_back(device1);
    
    NetworkDevice device2("SW-02", DeviceType::SWITCH, VendorType::JUNIPER);
    device2.addVLAN({20, "SERVERS", ""});
    devices.push_back(device2);
    
    NetworkDevice device3("RTR-01", DeviceType::ROUTER, VendorType::HUAWEI);
    device3.addRoute({"0.0.0.0/0", "10.0.0.1", "GigabitEthernet0/0", 1});
    devices.push_back(device3);
    
    GenerationOptions options;
    options.validate_config = false;
    
    auto results = generator->generateBatchConfiguration(devices, options);
    
    EXPECT_EQ(results.size(), 3);
    EXPECT_TRUE(results["SW-01"].success);
    EXPECT_TRUE(results["SW-02"].success);
    EXPECT_TRUE(results["RTR-01"].success);
    
    EXPECT_FALSE(results["SW-01"].configuration.empty());
    EXPECT_FALSE(results["SW-02"].configuration.empty());
    EXPECT_FALSE(results["RTR-01"].configuration.empty());
}

TEST_F(ConfigGeneratorTest, PreviewConfiguration) {
    std::string preview = generator->previewConfiguration(*device, VendorType::CISCO);
    
    EXPECT_FALSE(preview.empty());
    EXPECT_NE(preview.find("APERÇU DE CONFIGURATION"), std::string::npos);
    EXPECT_NE(preview.find("TEST-SW-01"), std::string::npos);
    EXPECT_NE(preview.find("Switch"), std::string::npos);
    EXPECT_NE(preview.find("Cisco"), std::string::npos);
}

TEST_F(ConfigGeneratorTest, FormatConfigurationAsJSON) {
    GenerationOptions options;
    options.output_format = OutputFormat::JSON;
    options.validate_config = false;
    
    GenerationResult result = generator->generateConfiguration(*device, options);
    
    EXPECT_TRUE(result.success);
    EXPECT_FALSE(result.configuration.empty());
    
    // Vérifier que c'est du JSON valide (contient des éléments JSON)
    EXPECT_NE(result.configuration.find("\"device_info\""), std::string::npos);
    EXPECT_NE(result.configuration.find("\"configuration\""), std::string::npos);
    EXPECT_NE(result.configuration.find("\"hostname\""), std::string::npos);
}

TEST_F(ConfigGeneratorTest, FormatConfigurationAsXML) {
    GenerationOptions options;
    options.output_format = OutputFormat::XML;
    options.validate_config = false;
    
    GenerationResult result = generator->generateConfiguration(*device, options);
    
    EXPECT_TRUE(result.success);
    EXPECT_FALSE(result.configuration.empty());
    
    // Vérifier que c'est du XML valide
    EXPECT_NE(result.configuration.find("<?xml version=\"1.0\""), std::string::npos);
    EXPECT_NE(result.configuration.find("<network_configuration>"), std::string::npos);
    EXPECT_NE(result.configuration.find("<device_info>"), std::string::npos);
    EXPECT_NE(result.configuration.find("</network_configuration>"), std::string::npos);
}

TEST_F(ConfigGeneratorTest, FormatConfigurationAsYAML) {
    GenerationOptions options;
    options.output_format = OutputFormat::YAML;
    options.validate_config = false;
    
    GenerationResult result = generator->generateConfiguration(*device, options);
    
    EXPECT_TRUE(result.success);
    EXPECT_FALSE(result.configuration.empty());
    
    // Vérifier que c'est du YAML valide
    EXPECT_NE(result.configuration.find("device_info:"), std::string::npos);
    EXPECT_NE(result.configuration.find("hostname:"), std::string::npos);
    EXPECT_NE(result.configuration.find("configuration: |"), std::string::npos);
}

TEST_F(ConfigGeneratorTest, ExportConfiguration) {
    GenerationOptions options;
    options.validate_config = false;
    
    GenerationResult result = generator->generateConfiguration(*device, options);
    EXPECT_TRUE(result.success);
    
    // Exporter en format texte
    std::string filename = "test_config.txt";
    bool success = generator->exportConfiguration(result.configuration, filename, OutputFormat::TEXT);
    EXPECT_TRUE(success);
    
    // Vérifier que le fichier existe
    std::ifstream file(filename);
    EXPECT_TRUE(file.is_open());
    file.close();
    
    // Nettoyer
    std::remove(filename.c_str());
}

TEST_F(ConfigGeneratorTest, ListAvailableTemplates) {
    auto templates = generator->listAvailableTemplates();
    
    EXPECT_FALSE(templates.empty());
    
    // Vérifier que les templates de base sont présents
    bool found_cisco = false, found_juniper = false, found_huawei = false;
    
    for (const auto& template_name : templates) {
        if (template_name.find("Cisco") != std::string::npos) found_cisco = true;
        if (template_name.find("Juniper") != std::string::npos) found_juniper = true;
        if (template_name.find("Huawei") != std::string::npos) found_huawei = true;
    }
    
    EXPECT_TRUE(found_cisco);
    EXPECT_TRUE(found_juniper);
    EXPECT_TRUE(found_huawei);
}

TEST_F(ConfigGeneratorTest, GenerationStatistics) {
    GenerationOptions options;
    options.validate_config = false;
    
    // Générer quelques configurations
    generator->generateConfiguration(*device, options);
    generator->generateConfiguration(*device, options);
    
    auto stats = generator->getGenerationStatistics();
    
    // Vérifier que des statistiques sont collectées
    EXPECT_FALSE(stats.empty());
    
    std::string report = generator->getLastGenerationReport();
    EXPECT_FALSE(report.empty());
    EXPECT_NE(report.find("STATISTIQUES DE GÉNÉRATION"), std::string::npos);
}

TEST_F(ConfigGeneratorTest, InvalidVendorHandling) {
    // Créer un équipement avec un vendor non supporté (simulation)
    NetworkDevice invalid_device("TEST", DeviceType::SWITCH, static_cast<VendorType>(999));
    
    GenerationOptions options;
    options.validate_config = false;
    
    GenerationResult result = generator->generateConfiguration(invalid_device, options);
    
    EXPECT_FALSE(result.success);
    EXPECT_FALSE(result.error_message.empty());
}