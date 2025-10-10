#pragma once
#include "NetworkDevice.h"
#include "VendorTemplate.h"
#include <string>
#include <vector>
#include <memory>

enum class ValidationLevel {
    BASIC,      // Validation de base (syntaxe)
    ADVANCED,   // Validation avancée (logique)
    STRICT      // Validation stricte (bonnes pratiques)
};

struct ValidationError {
    std::string message;
    std::string line_content;
    int line_number = -1;
    std::string severity; // "error", "warning", "info"
    std::string category; // "syntax", "logic", "security", "performance"
};

struct ValidationResult {
    bool is_valid = true;
    std::vector<ValidationError> errors;
    std::vector<ValidationError> warnings;
    std::string summary;
    
    void addError(const std::string& message, const std::string& category = "syntax", 
                  int line_number = -1, const std::string& line_content = "");
    void addWarning(const std::string& message, const std::string& category = "logic",
                    int line_number = -1, const std::string& line_content = "");
    bool hasErrors() const { return !errors.empty(); }
    bool hasWarnings() const { return !warnings.empty(); }
};

class ConfigValidator {
public:
    ConfigValidator(ValidationLevel level = ValidationLevel::ADVANCED);
    ~ConfigValidator() = default;

    // Validation de configuration générée
    ValidationResult validateDevice(const NetworkDevice& device);
    ValidationResult validateConfiguration(const std::string& config, VendorType vendor);
    ValidationResult validateConfigurationFile(const std::string& filename, VendorType vendor);

    // Validation de composants individuels
    ValidationResult validateInterfaces(const std::vector<Interface>& interfaces);
    ValidationResult validateVLANs(const std::vector<VLAN>& vlans);
    ValidationResult validateRouting(const std::vector<RoutingEntry>& routes);

    // Configuration du validateur
    void setValidationLevel(ValidationLevel level) { validation_level_ = level; }
    void enableRule(const std::string& rule_name);
    void disableRule(const std::string& rule_name);
    void setCustomRules(const std::vector<std::string>& rules);

    // Méthodes utilitaires
    std::vector<std::string> getAvailableRules() const;
    std::string getValidationReport(const ValidationResult& result) const;

private:
    ValidationLevel validation_level_;
    std::vector<std::string> enabled_rules_;
    std::vector<std::string> disabled_rules_;
    std::unique_ptr<VendorTemplate> current_template_;

    // Méthodes de validation internes
    void validateBasicSyntax(const std::string& config, ValidationResult& result);
    void validateLogicalConsistency(const NetworkDevice& device, ValidationResult& result);
    void validateSecurityBestPractices(const NetworkDevice& device, ValidationResult& result);
    void validatePerformanceOptimizations(const NetworkDevice& device, ValidationResult& result);
    
    // Validation spécifique par type d'équipement
    void validateSwitchConfiguration(const NetworkDevice& device, ValidationResult& result);
    void validateRouterConfiguration(const NetworkDevice& device, ValidationResult& result);
    
    // Utilitaires
    bool isRuleEnabled(const std::string& rule_name) const;
    void parseConfigurationLines(const std::string& config, std::vector<std::string>& lines);
};