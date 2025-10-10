#include "ConfigGenerator.h"
#include "VendorTemplate.h"
#include "vendors/CiscoTemplate.h"
#include <chrono>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <regex>
#include <iomanip>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

ConfigGenerator::ConfigGenerator() {
    validator_ = std::make_unique<ConfigValidator>();
    version_manager_ = std::make_shared<VersionManager>();
    template_directory_ = "./templates";
}

GenerationResult ConfigGenerator::generateConfiguration(const NetworkDevice& device, 
                                                      const GenerationOptions& options) {
    GenerationResult result;
    auto start_time = std::chrono::high_resolution_clock::now();
    
    try {
        // Obtenir le template du vendor
        auto vendor_template = getVendorTemplate(device.getVendorType());
        if (!vendor_template) {
            result.error_message = "Template non supporté pour le vendor " + device.getVendorTypeString();
            updateStatistics("generation_failed", false);
            return result;
        }
        
        // Générer la configuration
        std::string config = vendor_template->generateFullConfig(device);
        
        // Traitement des variables personnalisées
        if (!options.custom_variables.empty()) {
            config = processTemplate(config, device, options.custom_variables);
        }
        
        // Ajouter timestamp si demandé
        if (options.include_timestamp) {
            std::stringstream header;
            auto now = std::chrono::system_clock::now();
            auto time_t = std::chrono::system_clock::to_time_t(now);
            std::stringstream timestamp_ss;
            timestamp_ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
            
            // Format de commentaire selon le vendor
            std::string comment;
            switch (device.getVendorType()) {
                case VendorType::CISCO:
                    comment = "! Configuration générée le " + timestamp_ss.str() + "\n";
                    break;
                case VendorType::JUNIPER:
                    comment = "/* Configuration générée le " + timestamp_ss.str() + " */\n";
                    break;
                case VendorType::HUAWEI:
                    comment = "# Configuration générée le " + timestamp_ss.str() + "\n";
                    break;
                default:
                    comment = "! Configuration générée le " + timestamp_ss.str() + "\n";
                    break;
            }
            config = comment + config;
        }
        
        // Post-traitement
        if (!postProcessConfiguration(config, device)) {
            result.error_message = "Erreur lors du post-traitement de la configuration";
            updateStatistics("post_processing_failed", false);
            return result;
        }
        
        // Validation si demandée
        if (options.validate_config) {
            validator_->setValidationLevel(options.validation_level);
            result.validation_result = validator_->validateDevice(device);
            
            if (!result.validation_result.is_valid && options.validation_level == ValidationLevel::STRICT) {
                result.error_message = "Configuration invalide selon les critères stricts";
                updateStatistics("validation_failed", false);
                return result;
            }
        }
        
        // Formatage de sortie
        result.configuration = formatConfiguration(config, options.output_format);
        
        // Sauvegarde de version si demandée
        if (options.save_version && version_manager_) {
            result.version_id = version_manager_->saveVersion(
                device.getHostname(), 
                result.configuration,
                "Configuration générée automatiquement",
                "ConfigGenerator"
            );
        }
        
        result.success = true;
        updateStatistics("generation_success", true);
        
    } catch (const std::exception& e) {
        result.error_message = "Erreur lors de la génération: " + std::string(e.what());
        updateStatistics("generation_exception", false);
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    result.generation_time = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    
    return result;
}

std::string ConfigGenerator::generateBasicConfig(const NetworkDevice& device, VendorType vendor) {
    try {
        auto vendor_template = VendorTemplateFactory::createTemplate(vendor);
        return vendor_template->generateBasicConfig(device);
    } catch (const std::exception& e) {
        return "# Erreur: " + std::string(e.what());
    }
}

std::string ConfigGenerator::generateInterfaceConfig(const NetworkDevice& device, VendorType vendor) {
    try {
        auto vendor_template = VendorTemplateFactory::createTemplate(vendor);
        std::stringstream config;
        
        for (const auto& interface : device.getInterfaces()) {
            config << vendor_template->generateInterfaceConfig(interface);
        }
        
        return config.str();
    } catch (const std::exception& e) {
        return "# Erreur: " + std::string(e.what());
    }
}

std::string ConfigGenerator::generateVLANConfig(const NetworkDevice& device, VendorType vendor) {
    try {
        auto vendor_template = VendorTemplateFactory::createTemplate(vendor);
        std::stringstream config;
        
        for (const auto& vlan : device.getVLANs()) {
            config << vendor_template->generateVLANConfig(vlan);
        }
        
        return config.str();
    } catch (const std::exception& e) {
        return "# Erreur: " + std::string(e.what());
    }
}

std::string ConfigGenerator::generateRoutingConfig(const NetworkDevice& device, VendorType vendor) {
    try {
        auto vendor_template = VendorTemplateFactory::createTemplate(vendor);
        std::stringstream config;
        
        for (const auto& route : device.getRoutes()) {
            config << vendor_template->generateRoutingConfig(route);
        }
        
        return config.str();
    } catch (const std::exception& e) {
        return "# Erreur: " + std::string(e.what());
    }
}

std::string ConfigGenerator::generateSecurityConfig(const NetworkDevice& device, VendorType vendor) {
    try {
        auto vendor_template = VendorTemplateFactory::createTemplate(vendor);
        std::stringstream config;
        
        // Configuration de sécurité de base selon le vendor
        switch (vendor) {
            case VendorType::CISCO:
                config << "! Configuration de sécurité Cisco\n";
                config << "service password-encryption\n";
                config << "no ip http server\n";
                config << "no ip http secure-server\n";
                config << "ip ssh version 2\n";
                config << "line vty 0 4\n";
                config << " transport input ssh\n";
                config << " exec-timeout 5 0\n";
                break;
                
            case VendorType::JUNIPER:
                config << "/* Configuration de sécurité Juniper */\n";
                config << "system {\n";
                config << "    services {\n";
                config << "        ssh {\n";
                config << "            protocol-version v2;\n";
                config << "        }\n";
                config << "    }\n";
                config << "}\n";
                break;
                
            case VendorType::HUAWEI:
                config << "# Configuration de sécurité Huawei\n";
                config << "ssh server enable\n";
                config << "stelnet server enable\n";
                config << "user-interface vty 0 4\n";
                config << " authentication-mode aaa\n";
                config << " protocol inbound ssh\n";
                break;
                
            default:
                config << "# Configuration de sécurité générique\n";
                break;
        }
        
        return config.str();
    } catch (const std::exception& e) {
        return "# Erreur: " + std::string(e.what());
    }
}

GenerationResult ConfigGenerator::generateFromTemplate(const std::string& template_file,
                                                      const NetworkDevice& device,
                                                      const GenerationOptions& options) {
    GenerationResult result;
    
    try {
        // Lire le fichier template
        std::ifstream file(template_file);
        if (!file.is_open()) {
            result.error_message = "Impossible d'ouvrir le fichier template: " + template_file;
            return result;
        }
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string template_content = buffer.str();
        
        // Traiter le template
        std::string config = processTemplate(template_content, device, options.custom_variables);
        
        // Validation si demandée
        if (options.validate_config) {
            validator_->setValidationLevel(options.validation_level);
            result.validation_result = validator_->validateDevice(device);
        }
        
        result.configuration = formatConfiguration(config, options.output_format);
        result.success = true;
        
    } catch (const std::exception& e) {
        result.error_message = "Erreur lors du traitement du template: " + std::string(e.what());
    }
    
    return result;
}

std::map<std::string, GenerationResult> ConfigGenerator::generateBatchConfiguration(
    const std::vector<NetworkDevice>& devices,
    const GenerationOptions& options) {
    
    std::map<std::string, GenerationResult> results;
    
    for (const auto& device : devices) {
        GenerationResult result = generateConfiguration(device, options);
        results[device.getHostname()] = result;
        
        // Log du progrès
        updateStatistics("batch_device_processed", result.success);
    }
    
    return results;
}

bool ConfigGenerator::loadCustomTemplate(const std::string& vendor_name, const std::string& template_content) {
    try {
        // Valider le contenu du template
        if (template_content.empty()) {
            return false;
        }
        
        // Enregistrer le template personnalisé
        custom_vendors_[vendor_name] = []() -> std::unique_ptr<VendorTemplate> {
            // Pour l'instant, utiliser Cisco comme base
            return std::make_unique<CiscoTemplate>();
        };
        
        return true;
    } catch (const std::exception& e) {
        return false;
    }
}

bool ConfigGenerator::saveCustomTemplate(const std::string& vendor_name, 
                                        const std::string& template_content,
                                        const std::string& filename) {
    try {
        std::string full_path = template_directory_ + "/" + filename;
        std::ofstream file(full_path);
        
        if (!file.is_open()) {
            return false;
        }
        
        file << template_content;
        file.close();
        
        return loadCustomTemplate(vendor_name, template_content);
    } catch (const std::exception& e) {
        return false;
    }
}

std::vector<std::string> ConfigGenerator::listAvailableTemplates() const {
    std::vector<std::string> templates;
    
    // Templates de base
    templates.push_back("Cisco IOS");
    templates.push_back("Cisco NX-OS");
    templates.push_back("Juniper Junos");
    templates.push_back("Huawei VRP");
    templates.push_back("Huawei CloudEngine");
    
    // Templates personnalisés
    for (const auto& pair : custom_vendors_) {
        templates.push_back("Custom: " + pair.first);
    }
    
    return templates;
}

void ConfigGenerator::setValidationLevel(ValidationLevel level) {
    if (validator_) {
        validator_->setValidationLevel(level);
    }
}

void ConfigGenerator::setVersionManager(std::shared_ptr<VersionManager> version_manager) {
    version_manager_ = version_manager;
}

void ConfigGenerator::setTemplateDirectory(const std::string& directory) {
    template_directory_ = directory;
}

void ConfigGenerator::registerCustomVendor(const std::string& vendor_name, 
                                         std::function<std::unique_ptr<VendorTemplate>()> factory) {
    custom_vendors_[vendor_name] = factory;
}

std::string ConfigGenerator::formatConfiguration(const std::string& config, OutputFormat format) {
    switch (format) {
        case OutputFormat::JSON:
            return formatAsJSON(config, NetworkDevice("", DeviceType::SWITCH, VendorType::GENERIC));
        case OutputFormat::XML:
            return formatAsXML(config, NetworkDevice("", DeviceType::SWITCH, VendorType::GENERIC));
        case OutputFormat::YAML:
            return formatAsYAML(config, NetworkDevice("", DeviceType::SWITCH, VendorType::GENERIC));
        case OutputFormat::TEXT:
        default:
            return config;
    }
}

bool ConfigGenerator::exportConfiguration(const std::string& config, const std::string& filename, 
                                        OutputFormat format) {
    try {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        
        std::string formatted_config = formatConfiguration(config, format);
        file << formatted_config;
        file.close();
        
        updateStatistics("export_success", true);
        return true;
    } catch (const std::exception& e) {
        updateStatistics("export_failed", false);
        return false;
    }
}

std::string ConfigGenerator::previewConfiguration(const NetworkDevice& device, VendorType vendor) {
    try {
        auto vendor_template = VendorTemplateFactory::createTemplate(vendor);
        
        // Générer un aperçu limité
        std::stringstream preview;
        preview << "=== APERÇU DE CONFIGURATION ===\n";
        preview << "Équipement: " << device.getHostname() << "\n";
        preview << "Type: " << device.getDeviceTypeString() << "\n";
        preview << "Vendor: " << device.getVendorTypeString() << "\n\n";
        
        // Configuration de base (limitée)
        std::string basic_config = vendor_template->generateBasicConfig(device);
        std::stringstream ss(basic_config);
        std::string line;
        int line_count = 0;
        
        while (std::getline(ss, line) && line_count < 20) {
            preview << line << "\n";
            line_count++;
        }
        
        if (line_count >= 20) {
            preview << "... (configuration tronquée pour l'aperçu)\n";
        }
        
        return preview.str();
    } catch (const std::exception& e) {
        return "Erreur lors de la génération de l'aperçu: " + std::string(e.what());
    }
}

std::map<std::string, int> ConfigGenerator::getGenerationStatistics() const {
    return generation_stats_;
}

std::string ConfigGenerator::getLastGenerationReport() const {
    return last_report_;
}

// Méthodes privées

std::unique_ptr<VendorTemplate> ConfigGenerator::getVendorTemplate(VendorType vendor) {
    try {
        return VendorTemplateFactory::createTemplate(vendor);
    } catch (const std::exception& e) {
        return nullptr;
    }
}

std::string ConfigGenerator::processTemplate(const std::string& template_content, 
                                           const NetworkDevice& device,
                                           const std::map<std::string, std::string>& variables) {
    std::string processed = template_content;
    
    // Variables par défaut
    std::map<std::string, std::string> all_variables = {
        {"{{HOSTNAME}}", device.getHostname()},
        {"{{DEVICE_TYPE}}", device.getDeviceTypeString()},
        {"{{VENDOR}}", device.getVendorTypeString()},
        {"{{MANAGEMENT_IP}}", device.getManagementIP()},
        {"{{TIMESTAMP}}", std::to_string(std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()))}
    };
    
    // Ajouter les variables personnalisées
    all_variables.insert(variables.begin(), variables.end());
    
    // Remplacer toutes les variables
    for (const auto& pair : all_variables) {
        size_t pos = 0;
        while ((pos = processed.find(pair.first, pos)) != std::string::npos) {
            processed.replace(pos, pair.first.length(), pair.second);
            pos += pair.second.length();
        }
    }
    
    return processed;
}

std::string ConfigGenerator::formatAsJSON(const std::string& config, const NetworkDevice& device) {
    json j;
    j["device_info"] = {
        {"hostname", device.getHostname()},
        {"type", device.getDeviceTypeString()},
        {"vendor", device.getVendorTypeString()}
    };
    j["configuration"] = config;
    j["generated_at"] = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    
    return j.dump(2);
}

std::string ConfigGenerator::formatAsXML(const std::string& config, const NetworkDevice& device) {
    std::stringstream xml;
    xml << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    xml << "<network_configuration>\n";
    xml << "  <device_info>\n";
    xml << "    <hostname>" << device.getHostname() << "</hostname>\n";
    xml << "    <type>" << device.getDeviceTypeString() << "</type>\n";
    xml << "    <vendor>" << device.getVendorTypeString() << "</vendor>\n";
    xml << "  </device_info>\n";
    xml << "  <configuration><![CDATA[\n" << config << "\n]]></configuration>\n";
    xml << "  <generated_at>" << std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()) << "</generated_at>\n";
    xml << "</network_configuration>\n";
    
    return xml.str();
}

std::string ConfigGenerator::formatAsYAML(const std::string& config, const NetworkDevice& device) {
    std::stringstream yaml;
    yaml << "device_info:\n";
    yaml << "  hostname: " << device.getHostname() << "\n";
    yaml << "  type: " << device.getDeviceTypeString() << "\n";
    yaml << "  vendor: " << device.getVendorTypeString() << "\n";
    yaml << "configuration: |\n";
    
    // Indenter chaque ligne de la configuration
    std::stringstream ss(config);
    std::string line;
    while (std::getline(ss, line)) {
        yaml << "  " << line << "\n";
    }
    
    yaml << "generated_at: " << std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()) << "\n";
    
    return yaml.str();
}

bool ConfigGenerator::postProcessConfiguration(std::string& config, const NetworkDevice& device) {
    try {
        // Nettoyage des lignes vides multiples
        std::regex multiple_newlines(R"(\n\s*\n\s*\n)");
        config = std::regex_replace(config, multiple_newlines, "\n\n");
        
        // Suppression des espaces en fin de ligne
        std::regex trailing_spaces(R"([ \t]+$)");
        config = std::regex_replace(config, trailing_spaces, "");
        
        // Ajout d'une ligne vide à la fin si nécessaire
        if (!config.empty() && config.back() != '\n') {
            config += "\n";
        }
        
        return true;
    } catch (const std::exception& e) {
        return false;
    }
}

void ConfigGenerator::updateStatistics(const std::string& operation, bool success) {
    generation_stats_[operation]++;
    if (success) {
        generation_stats_[operation + "_success"]++;
    } else {
        generation_stats_[operation + "_failed"]++;
    }
    
    // Mettre à jour le rapport
    std::stringstream report;
    report << "=== STATISTIQUES DE GÉNÉRATION ===\n";
    for (const auto& pair : generation_stats_) {
        report << pair.first << ": " << pair.second << "\n";
    }
    last_report_ = report.str();
}