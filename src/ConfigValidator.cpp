#include "ConfigValidator.h"
#include "VendorTemplate.h"
#include <regex>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <set>

void ValidationResult::addError(const std::string& message, const std::string& category,
                               int line_number, const std::string& line_content) {
    ValidationError error;
    error.message = message;
    error.category = category;
    error.line_number = line_number;
    error.line_content = line_content;
    error.severity = "error";
    errors.push_back(error);
    is_valid = false;
}

void ValidationResult::addWarning(const std::string& message, const std::string& category,
                                 int line_number, const std::string& line_content) {
    ValidationError warning;
    warning.message = message;
    warning.category = category;
    warning.line_number = line_number;
    warning.line_content = line_content;
    warning.severity = "warning";
    warnings.push_back(warning);
}

ConfigValidator::ConfigValidator(ValidationLevel level) : validation_level_(level) {
    // Règles de validation par défaut activées
    enabled_rules_ = {
        "validate_ip_addresses",
        "validate_vlan_ids",
        "validate_interface_names",
        "validate_hostname",
        "check_duplicate_vlans",
        "check_duplicate_interfaces",
        "check_ip_conflicts",
        "validate_routing_entries",
        "check_security_basics"
    };
    
    if (validation_level_ >= ValidationLevel::ADVANCED) {
        enabled_rules_.insert(enabled_rules_.end(), {
            "check_logical_consistency",
            "validate_vlan_assignments",
            "check_routing_loops",
            "validate_trunk_configurations"
        });
    }
    
    if (validation_level_ >= ValidationLevel::STRICT) {
        enabled_rules_.insert(enabled_rules_.end(), {
            "enforce_naming_conventions",
            "check_performance_optimizations",
            "validate_security_best_practices",
            "check_redundancy_configurations"
        });
    }
}

ValidationResult ConfigValidator::validateDevice(const NetworkDevice& device) {
    ValidationResult result;
    
    try {
        // Validation de base de l'équipement
        if (device.getHostname().empty()) {
            result.addError("Le nom d'hôte ne peut pas être vide", "syntax");
        }
        
        // Créer un template pour validation spécifique au vendor
        current_template_ = VendorTemplateFactory::createTemplate(device.getVendorType());
        
        // Valider le hostname selon le vendor
        if (isRuleEnabled("validate_hostname") && 
            !current_template_->validateHostname(device.getHostname())) {
            result.addError("Nom d'hôte invalide pour le vendor " + 
                          device.getVendorTypeString(), "syntax");
        }
        
        // Valider les interfaces
        ValidationResult interface_result = validateInterfaces(device.getInterfaces());
        result.errors.insert(result.errors.end(), 
                           interface_result.errors.begin(), 
                           interface_result.errors.end());
        result.warnings.insert(result.warnings.end(),
                             interface_result.warnings.begin(),
                             interface_result.warnings.end());
        
        // Valider les VLANs
        ValidationResult vlan_result = validateVLANs(device.getVLANs());
        result.errors.insert(result.errors.end(),
                           vlan_result.errors.begin(),
                           vlan_result.errors.end());
        result.warnings.insert(result.warnings.end(),
                             vlan_result.warnings.begin(),
                             vlan_result.warnings.end());
        
        // Valider le routage
        ValidationResult routing_result = validateRouting(device.getRoutes());
        result.errors.insert(result.errors.end(),
                           routing_result.errors.begin(),
                           routing_result.errors.end());
        result.warnings.insert(result.warnings.end(),
                             routing_result.warnings.begin(),
                             routing_result.warnings.end());
        
        // Validation avancée
        if (validation_level_ >= ValidationLevel::ADVANCED) {
            validateLogicalConsistency(device, result);
        }
        
        // Validation stricte
        if (validation_level_ >= ValidationLevel::STRICT) {
            validateSecurityBestPractices(device, result);
            validatePerformanceOptimizations(device, result);
        }
        
        // Validation spécifique par type d'équipement
        switch (device.getDeviceType()) {
            case DeviceType::SWITCH:
                validateSwitchConfiguration(device, result);
                break;
            case DeviceType::ROUTER:
                validateRouterConfiguration(device, result);
                break;
            default:
                break;
        }
        
        // Générer le résumé
        std::stringstream summary;
        summary << "Validation terminée: ";
        summary << result.errors.size() << " erreur(s), ";
        summary << result.warnings.size() << " avertissement(s)";
        result.summary = summary.str();
        
        result.is_valid = result.errors.empty();
        
    } catch (const std::exception& e) {
        result.addError("Erreur lors de la validation: " + std::string(e.what()), "system");
    }
    
    return result;
}

ValidationResult ConfigValidator::validateInterfaces(const std::vector<Interface>& interfaces) {
    ValidationResult result;
    std::set<std::string> interface_names;
    std::set<std::string> ip_addresses;
    
    for (size_t i = 0; i < interfaces.size(); ++i) {
        const auto& interface = interfaces[i];
        
        // Vérifier les noms d'interface dupliqués
        if (isRuleEnabled("check_duplicate_interfaces")) {
            if (interface_names.find(interface.name) != interface_names.end()) {
                result.addError("Interface dupliquée: " + interface.name, "logic");
            } else {
                interface_names.insert(interface.name);
            }
        }
        
        // Valider le nom d'interface selon le vendor
        if (isRuleEnabled("validate_interface_names") && current_template_ &&
            !current_template_->validateInterfaceName(interface.name)) {
            result.addError("Nom d'interface invalide: " + interface.name, "syntax");
        }
        
        // Valider les adresses IP
        if (isRuleEnabled("validate_ip_addresses") && !interface.ip_address.empty()) {
            if (!current_template_->validateIPAddress(interface.ip_address)) {
                result.addError("Adresse IP invalide: " + interface.ip_address + 
                              " sur l'interface " + interface.name, "syntax");
            }
            
            // Vérifier les conflits d'IP
            if (isRuleEnabled("check_ip_conflicts")) {
                if (ip_addresses.find(interface.ip_address) != ip_addresses.end()) {
                    result.addError("Conflit d'adresse IP: " + interface.ip_address, "logic");
                } else {
                    ip_addresses.insert(interface.ip_address);
                }
            }
        }
        
        // Valider les VLAN IDs
        if (isRuleEnabled("validate_vlan_ids") && interface.vlan_id > 0) {
            if (!current_template_->validateVLANID(interface.vlan_id)) {
                result.addError("VLAN ID invalide: " + std::to_string(interface.vlan_id) +
                              " sur l'interface " + interface.name, "syntax");
            }
        }
        
        // Vérifications avancées
        if (validation_level_ >= ValidationLevel::ADVANCED) {
            // Vérifier la cohérence des configurations trunk
            if (isRuleEnabled("validate_trunk_configurations") && 
                interface.access_mode == "trunk" && interface.allowed_vlans.empty()) {
                result.addWarning("Interface trunk sans VLANs autorisés: " + interface.name, "logic");
            }
        }
    }
    
    return result;
}

ValidationResult ConfigValidator::validateVLANs(const std::vector<VLAN>& vlans) {
    ValidationResult result;
    std::set<int> vlan_ids;
    
    for (const auto& vlan : vlans) {
        // Vérifier les VLAN IDs dupliqués
        if (isRuleEnabled("check_duplicate_vlans")) {
            if (vlan_ids.find(vlan.id) != vlan_ids.end()) {
                result.addError("VLAN ID dupliqué: " + std::to_string(vlan.id), "logic");
            } else {
                vlan_ids.insert(vlan.id);
            }
        }
        
        // Valider les VLAN IDs
        if (isRuleEnabled("validate_vlan_ids") && current_template_ &&
            !current_template_->validateVLANID(vlan.id)) {
            result.addError("VLAN ID invalide: " + std::to_string(vlan.id), "syntax");
        }
        
        // Vérifier les conventions de nommage
        if (validation_level_ >= ValidationLevel::STRICT && 
            isRuleEnabled("enforce_naming_conventions")) {
            if (vlan.name.empty()) {
                result.addWarning("VLAN " + std::to_string(vlan.id) + " sans nom", "logic");
            }
        }
    }
    
    return result;
}

ValidationResult ConfigValidator::validateRouting(const std::vector<RoutingEntry>& routes) {
    ValidationResult result;
    
    for (const auto& route : routes) {
        // Valider les adresses réseau
        if (isRuleEnabled("validate_ip_addresses")) {
            if (!current_template_->validateIPAddress(route.next_hop)) {
                result.addError("Next-hop invalide: " + route.next_hop, "syntax");
            }
        }
        
        // Vérifications avancées pour les boucles de routage
        if (validation_level_ >= ValidationLevel::ADVANCED && 
            isRuleEnabled("check_routing_loops")) {
            // Implémentation simplifiée - dans un vrai système, 
            // cela nécessiterait une analyse plus complexe
            if (route.network == route.next_hop) {
                result.addError("Boucle de routage potentielle détectée", "logic");
            }
        }
    }
    
    return result;
}

void ConfigValidator::validateLogicalConsistency(const NetworkDevice& device, ValidationResult& result) {
    // Vérifier que tous les VLANs utilisés sur les interfaces sont définis
    if (isRuleEnabled("validate_vlan_assignments")) {
        std::set<int> defined_vlans;
        for (const auto& vlan : device.getVLANs()) {
            defined_vlans.insert(vlan.id);
        }
        
        for (const auto& interface : device.getInterfaces()) {
            if (interface.vlan_id > 0 && 
                defined_vlans.find(interface.vlan_id) == defined_vlans.end()) {
                result.addWarning("VLAN " + std::to_string(interface.vlan_id) + 
                                " utilisé sur l'interface " + interface.name + 
                                " mais non défini", "logic");
            }
            
            for (int allowed_vlan : interface.allowed_vlans) {
                if (defined_vlans.find(allowed_vlan) == defined_vlans.end()) {
                    result.addWarning("VLAN " + std::to_string(allowed_vlan) + 
                                    " autorisé sur l'interface " + interface.name + 
                                    " mais non défini", "logic");
                }
            }
        }
    }
}

void ConfigValidator::validateSecurityBestPractices(const NetworkDevice& device, ValidationResult& result) {
    if (isRuleEnabled("validate_security_best_practices")) {
        // Vérifier que les mots de passe ne sont pas vides
        if (device.getManagementIP().empty()) {
            result.addWarning("Aucune adresse IP de gestion configurée", "security");
        }
        
        // Autres vérifications de sécurité...
    }
}

void ConfigValidator::validatePerformanceOptimizations(const NetworkDevice& device, ValidationResult& result) {
    if (isRuleEnabled("check_performance_optimizations")) {
        // Vérifier les optimisations de performance
        // Par exemple, trop d'interfaces sur un seul VLAN
        std::map<int, int> vlan_interface_count;
        for (const auto& interface : device.getInterfaces()) {
            if (interface.vlan_id > 0) {
                vlan_interface_count[interface.vlan_id]++;
            }
        }
        
        for (const auto& pair : vlan_interface_count) {
            if (pair.second > 100) {
                result.addWarning("VLAN " + std::to_string(pair.first) + 
                                " a plus de 100 interfaces, considérer la segmentation", 
                                "performance");
            }
        }
    }
}

void ConfigValidator::validateSwitchConfiguration(const NetworkDevice& device, ValidationResult& result) {
    // Validations spécifiques aux switches
    if (device.getVLANs().empty()) {
        result.addWarning("Aucun VLAN configuré sur le switch", "logic");
    }
}

void ConfigValidator::validateRouterConfiguration(const NetworkDevice& device, ValidationResult& result) {
    // Validations spécifiques aux routeurs
    if (device.getRoutes().empty()) {
        result.addWarning("Aucune route configurée sur le routeur", "logic");
    }
}

bool ConfigValidator::isRuleEnabled(const std::string& rule_name) const {
    return std::find(enabled_rules_.begin(), enabled_rules_.end(), rule_name) != enabled_rules_.end() &&
           std::find(disabled_rules_.begin(), disabled_rules_.end(), rule_name) == disabled_rules_.end();
}

void ConfigValidator::enableRule(const std::string& rule_name) {
    if (std::find(enabled_rules_.begin(), enabled_rules_.end(), rule_name) == enabled_rules_.end()) {
        enabled_rules_.push_back(rule_name);
    }
    disabled_rules_.erase(
        std::remove(disabled_rules_.begin(), disabled_rules_.end(), rule_name),
        disabled_rules_.end());
}

void ConfigValidator::disableRule(const std::string& rule_name) {
    if (std::find(disabled_rules_.begin(), disabled_rules_.end(), rule_name) == disabled_rules_.end()) {
        disabled_rules_.push_back(rule_name);
    }
}

std::vector<std::string> ConfigValidator::getAvailableRules() const {
    return {
        "validate_ip_addresses",
        "validate_vlan_ids", 
        "validate_interface_names",
        "validate_hostname",
        "check_duplicate_vlans",
        "check_duplicate_interfaces",
        "check_ip_conflicts",
        "validate_routing_entries",
        "check_security_basics",
        "check_logical_consistency",
        "validate_vlan_assignments",
        "check_routing_loops",
        "validate_trunk_configurations",
        "enforce_naming_conventions",
        "check_performance_optimizations",
        "validate_security_best_practices",
        "check_redundancy_configurations"
    };
}

std::string ConfigValidator::getValidationReport(const ValidationResult& result) const {
    std::stringstream report;
    
    report << "=== RAPPORT DE VALIDATION ===\n\n";
    report << "Statut: " << (result.is_valid ? "VALIDE" : "INVALIDE") << "\n";
    report << "Résumé: " << result.summary << "\n\n";
    
    if (!result.errors.empty()) {
        report << "ERREURS (" << result.errors.size() << "):\n";
        for (size_t i = 0; i < result.errors.size(); ++i) {
            const auto& error = result.errors[i];
            report << "  " << (i + 1) << ". [" << error.category << "] " << error.message;
            if (error.line_number > 0) {
                report << " (ligne " << error.line_number << ")";
            }
            report << "\n";
        }
        report << "\n";
    }
    
    if (!result.warnings.empty()) {
        report << "AVERTISSEMENTS (" << result.warnings.size() << "):\n";
        for (size_t i = 0; i < result.warnings.size(); ++i) {
            const auto& warning = result.warnings[i];
            report << "  " << (i + 1) << ". [" << warning.category << "] " << warning.message;
            if (warning.line_number > 0) {
                report << " (ligne " << warning.line_number << ")";
            }
            report << "\n";
        }
    }
    
    return report.str();
}