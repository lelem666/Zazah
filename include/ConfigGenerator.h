#pragma once
#include "NetworkDevice.h"
#include "VendorTemplate.h"
#include "ConfigValidator.h"
#include "VersionManager.h"
#include <memory>
#include <map>
#include <functional>

enum class OutputFormat {
    TEXT,
    JSON,
    XML,
    YAML
};

struct GenerationOptions {
    bool include_comments = true;
    bool include_timestamp = true;
    bool validate_config = true;
    bool save_version = false;
    ValidationLevel validation_level = ValidationLevel::ADVANCED;
    OutputFormat output_format = OutputFormat::TEXT;
    std::string template_path = "";
    std::map<std::string, std::string> custom_variables;
};

struct GenerationResult {
    bool success = false;
    std::string configuration;
    ValidationResult validation_result;
    std::string version_id;
    std::string error_message;
    std::chrono::milliseconds generation_time{0};
};

class ConfigGenerator {
public:
    ConfigGenerator();
    ~ConfigGenerator() = default;

    // Génération de configuration principale
    GenerationResult generateConfiguration(const NetworkDevice& device, 
                                         const GenerationOptions& options = GenerationOptions{});
    
    // Génération par sections
    std::string generateBasicConfig(const NetworkDevice& device, VendorType vendor);
    std::string generateInterfaceConfig(const NetworkDevice& device, VendorType vendor);
    std::string generateVLANConfig(const NetworkDevice& device, VendorType vendor);
    std::string generateRoutingConfig(const NetworkDevice& device, VendorType vendor);
    std::string generateSecurityConfig(const NetworkDevice& device, VendorType vendor);

    // Génération à partir de templates
    GenerationResult generateFromTemplate(const std::string& template_file,
                                        const NetworkDevice& device,
                                        const GenerationOptions& options = GenerationOptions{});
    
    // Génération batch pour plusieurs équipements
    std::map<std::string, GenerationResult> generateBatchConfiguration(
        const std::vector<NetworkDevice>& devices,
        const GenerationOptions& options = GenerationOptions{});

    // Gestion des templates personnalisés
    bool loadCustomTemplate(const std::string& vendor_name, const std::string& template_content);
    bool saveCustomTemplate(const std::string& vendor_name, const std::string& template_content,
                           const std::string& filename);
    std::vector<std::string> listAvailableTemplates() const;

    // Configuration du générateur
    void setValidationLevel(ValidationLevel level);
    void setVersionManager(std::shared_ptr<VersionManager> version_manager);
    void setTemplateDirectory(const std::string& directory);
    void registerCustomVendor(const std::string& vendor_name, 
                             std::function<std::unique_ptr<VendorTemplate>()> factory);

    // Utilitaires
    std::string formatConfiguration(const std::string& config, OutputFormat format);
    bool exportConfiguration(const std::string& config, const std::string& filename, 
                           OutputFormat format = OutputFormat::TEXT);
    std::string previewConfiguration(const NetworkDevice& device, VendorType vendor);

    // Statistiques et rapports
    std::map<std::string, int> getGenerationStatistics() const;
    std::string getLastGenerationReport() const;

private:
    std::unique_ptr<ConfigValidator> validator_;
    std::shared_ptr<VersionManager> version_manager_;
    std::string template_directory_;
    std::map<std::string, std::function<std::unique_ptr<VendorTemplate>()>> custom_vendors_;
    
    // Statistiques
    mutable std::map<std::string, int> generation_stats_;
    mutable std::string last_report_;

    // Méthodes internes
    std::unique_ptr<VendorTemplate> getVendorTemplate(VendorType vendor);
    std::string processTemplate(const std::string& template_content, 
                               const NetworkDevice& device,
                               const std::map<std::string, std::string>& variables);
    
    // Formatage de sortie
    std::string formatAsJSON(const std::string& config, const NetworkDevice& device);
    std::string formatAsXML(const std::string& config, const NetworkDevice& device);
    std::string formatAsYAML(const std::string& config, const NetworkDevice& device);
    
    // Validation et post-traitement
    bool postProcessConfiguration(std::string& config, const NetworkDevice& device);
    void updateStatistics(const std::string& operation, bool success);
};