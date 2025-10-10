#include "VersionManager.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <filesystem>
#include <random>
#include <set>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
namespace fs = std::filesystem;

VersionManager::VersionManager(const std::string& storage_path) : storage_path_(storage_path) {
    // Créer le répertoire de stockage s'il n'existe pas
    try {
        fs::create_directories(storage_path_);
    } catch (const std::exception& e) {
        // Log l'erreur mais continue
    }
}

std::string VersionManager::saveVersion(const std::string& device_name, const std::string& config,
                                       const std::string& description, const std::string& author) {
    try {
        ConfigVersion version;
        version.version_id = generateVersionId();
        version.description = description;
        version.author = author;
        version.timestamp = std::chrono::system_clock::now();
        version.config_content = config;
        version.checksum = calculateChecksum(config);
        
        // Métadonnées supplémentaires
        version.metadata["device_name"] = device_name;
        version.metadata["config_size"] = std::to_string(config.size());
        version.metadata["lines_count"] = std::to_string(std::count(config.begin(), config.end(), '\n'));
        
        if (saveVersionToFile(version, device_name)) {
            return version.version_id;
        }
    } catch (const std::exception& e) {
        // Log l'erreur
    }
    
    return "";
}

bool VersionManager::loadVersion(const std::string& device_name, const std::string& version_id, std::string& config) {
    try {
        ConfigVersion version;
        if (loadVersionFromFile(device_name, version_id, version)) {
            config = version.config_content;
            
            // Vérifier l'intégrité avec le checksum
            if (calculateChecksum(config) != version.checksum) {
                return false; // Fichier corrompu
            }
            
            return true;
        }
    } catch (const std::exception& e) {
        // Log l'erreur
    }
    
    return false;
}

bool VersionManager::deleteVersion(const std::string& device_name, const std::string& version_id) {
    try {
        std::string file_path = getVersionFilePath(device_name, version_id);
        return fs::remove(file_path);
    } catch (const std::exception& e) {
        return false;
    }
}

std::vector<ConfigVersion> VersionManager::listVersions(const std::string& device_name) const {
    std::vector<ConfigVersion> versions;
    
    try {
        std::string device_path = getDeviceVersionPath(device_name);
        
        if (fs::exists(device_path)) {
            for (const auto& entry : fs::directory_iterator(device_path)) {
                if (entry.is_regular_file() && entry.path().extension() == ".json") {
                    std::string version_id = entry.path().stem().string();
                    ConfigVersion version;
                    if (loadVersionFromFile(device_name, version_id, version)) {
                        versions.push_back(version);
                    }
                }
            }
        }
        
        // Trier par timestamp (plus récent en premier)
        std::sort(versions.begin(), versions.end(),
                 [](const ConfigVersion& a, const ConfigVersion& b) {
                     return a.timestamp > b.timestamp;
                 });
    } catch (const std::exception& e) {
        // Log l'erreur
    }
    
    return versions;
}

std::vector<ConfigVersion> VersionManager::searchVersions(const std::string& device_name, 
                                                        const std::string& search_term) const {
    std::vector<ConfigVersion> all_versions = listVersions(device_name);
    std::vector<ConfigVersion> matching_versions;
    
    std::string lower_search = search_term;
    std::transform(lower_search.begin(), lower_search.end(), lower_search.begin(), ::tolower);
    
    for (const auto& version : all_versions) {
        std::string lower_desc = version.description;
        std::transform(lower_desc.begin(), lower_desc.end(), lower_desc.begin(), ::tolower);
        
        std::string lower_author = version.author;
        std::transform(lower_author.begin(), lower_author.end(), lower_author.begin(), ::tolower);
        
        if (lower_desc.find(lower_search) != std::string::npos ||
            lower_author.find(lower_search) != std::string::npos ||
            version.version_id.find(search_term) != std::string::npos) {
            matching_versions.push_back(version);
        }
    }
    
    return matching_versions;
}

ConfigVersion VersionManager::getLatestVersion(const std::string& device_name) const {
    std::vector<ConfigVersion> versions = listVersions(device_name);
    if (!versions.empty()) {
        return versions[0]; // Déjà trié par timestamp décroissant
    }
    return ConfigVersion{};
}

ConfigVersion VersionManager::getVersionInfo(const std::string& device_name, const std::string& version_id) const {
    ConfigVersion version;
    loadVersionFromFile(device_name, version_id, version);
    return version;
}

ConfigDiff VersionManager::compareVersions(const std::string& device_name, 
                                         const std::string& version1_id, 
                                         const std::string& version2_id) const {
    ConfigDiff diff;
    
    try {
        std::string config1, config2;
        // Cast const away pour appeler loadVersion (méthode non-const)
        VersionManager* non_const_this = const_cast<VersionManager*>(this);
        if (non_const_this->loadVersion(device_name, version1_id, config1) &&
            non_const_this->loadVersion(device_name, version2_id, config2)) {
            diff = calculateDiff(config1, config2);
        }
    } catch (const std::exception& e) {
        diff.summary = "Erreur lors de la comparaison: " + std::string(e.what());
    }
    
    return diff;
}

ConfigDiff VersionManager::compareWithCurrent(const std::string& device_name, 
                                            const std::string& current_config) const {
    ConfigDiff diff;
    
    try {
        ConfigVersion latest = getLatestVersion(device_name);
        if (!latest.version_id.empty()) {
            diff = calculateDiff(latest.config_content, current_config);
        }
    } catch (const std::exception& e) {
        diff.summary = "Erreur lors de la comparaison: " + std::string(e.what());
    }
    
    return diff;
}

bool VersionManager::rollbackToVersion(const std::string& device_name, const std::string& version_id) {
    try {
        std::string config;
        if (loadVersion(device_name, version_id, config)) {
            // Sauvegarder la version actuelle avant le rollback
            ConfigVersion latest = getLatestVersion(device_name);
            if (!latest.version_id.empty()) {
                saveVersion(device_name, latest.config_content, 
                          "Sauvegarde avant rollback vers " + version_id, "system");
            }
            
            // Créer une nouvelle version avec le contenu du rollback
            std::string rollback_version = saveVersion(device_name, config, 
                                                     "Rollback vers version " + version_id, "system");
            return !rollback_version.empty();
        }
    } catch (const std::exception& e) {
        // Log l'erreur
    }
    
    return false;
}

std::string VersionManager::createRollbackConfig(const std::string& device_name, const std::string& version_id) {
    std::string config;
    loadVersion(device_name, version_id, config);
    return config;
}

void VersionManager::archiveOldVersions(const std::string& device_name, int keep_count) {
    try {
        std::vector<ConfigVersion> versions = listVersions(device_name);
        
        if (static_cast<int>(versions.size()) > keep_count) {
            // Supprimer les versions les plus anciennes
            for (size_t i = keep_count; i < versions.size(); ++i) {
                deleteVersion(device_name, versions[i].version_id);
            }
        }
    } catch (const std::exception& e) {
        // Log l'erreur
    }
}

void VersionManager::cleanupVersions(const std::string& device_name, 
                                   std::chrono::system_clock::duration max_age) {
    try {
        std::vector<ConfigVersion> versions = listVersions(device_name);
        auto cutoff_time = std::chrono::system_clock::now() - max_age;
        
        for (const auto& version : versions) {
            if (version.timestamp < cutoff_time) {
                deleteVersion(device_name, version.version_id);
            }
        }
    } catch (const std::exception& e) {
        // Log l'erreur
    }
}

std::map<std::string, int> VersionManager::getVersionStatistics(const std::string& device_name) const {
    std::map<std::string, int> stats;
    
    try {
        std::vector<ConfigVersion> versions = listVersions(device_name);
        stats["total_versions"] = static_cast<int>(versions.size());
        
        std::map<std::string, int> authors;
        for (const auto& version : versions) {
            authors[version.author]++;
        }
        
        stats["unique_authors"] = static_cast<int>(authors.size());
        
        if (!versions.empty()) {
            auto oldest = std::min_element(versions.begin(), versions.end(),
                                         [](const ConfigVersion& a, const ConfigVersion& b) {
                                             return a.timestamp < b.timestamp;
                                         });
            
            auto duration = std::chrono::system_clock::now() - oldest->timestamp;
            auto days = std::chrono::duration_cast<std::chrono::hours>(duration).count() / 24;
            stats["days_since_first_version"] = static_cast<int>(days);
        }
    } catch (const std::exception& e) {
        // Log l'erreur
    }
    
    return stats;
}

std::string VersionManager::generateVersionReport(const std::string& device_name) const {
    std::stringstream report;
    
    try {
        std::vector<ConfigVersion> versions = listVersions(device_name);
        std::map<std::string, int> stats = getVersionStatistics(device_name);
        
        report << "=== RAPPORT DE VERSIONS POUR " << device_name << " ===\n\n";
        report << "Nombre total de versions: " << stats["total_versions"] << "\n";
        report << "Nombre d'auteurs uniques: " << stats["unique_authors"] << "\n";
        
        if (stats.find("days_since_first_version") != stats.end()) {
            report << "Jours depuis la première version: " << stats["days_since_first_version"] << "\n";
        }
        
        report << "\nVersions récentes:\n";
        int count = 0;
        for (const auto& version : versions) {
            if (count >= 10) break; // Limiter à 10 versions récentes
            
            auto time_t = std::chrono::system_clock::to_time_t(version.timestamp);
            report << "  " << version.version_id << " - " 
                   << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S")
                   << " - " << version.author << " - " << version.description << "\n";
            count++;
        }
    } catch (const std::exception& e) {
        report << "Erreur lors de la génération du rapport: " << e.what() << "\n";
    }
    
    return report.str();
}

// Méthodes privées

std::string VersionManager::generateVersionId() const {
    // Générer un ID unique basé sur timestamp + random
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1000, 9999);
    
    return std::to_string(timestamp) + "_" + std::to_string(dis(gen));
}

std::string VersionManager::calculateChecksum(const std::string& content) const {
    // Implémentation simple de checksum (dans un vrai projet, utiliser SHA256)
    std::hash<std::string> hasher;
    return std::to_string(hasher(content));
}

std::string VersionManager::getDeviceVersionPath(const std::string& device_name) const {
    return storage_path_ + "/" + device_name;
}

std::string VersionManager::getVersionFilePath(const std::string& device_name, const std::string& version_id) const {
    return getDeviceVersionPath(device_name) + "/" + version_id + ".json";
}

bool VersionManager::saveVersionToFile(const ConfigVersion& version, const std::string& device_name) {
    try {
        std::string device_path = getDeviceVersionPath(device_name);
        fs::create_directories(device_path);
        
        json j;
        j["version_id"] = version.version_id;
        j["description"] = version.description;
        j["author"] = version.author;
        j["timestamp"] = std::chrono::duration_cast<std::chrono::milliseconds>(
            version.timestamp.time_since_epoch()).count();
        j["checksum"] = version.checksum;
        j["metadata"] = version.metadata;
        
        std::string content = version.config_content;
        if (compression_enabled_) {
            content = compressContent(content);
            j["compressed"] = true;
        }
        if (encryption_enabled_) {
            content = encryptContent(content);
            j["encrypted"] = true;
        }
        
        j["config_content"] = content;
        
        std::string file_path = getVersionFilePath(device_name, version.version_id);
        std::ofstream file(file_path);
        file << j.dump(2);
        
        return file.good();
    } catch (const std::exception& e) {
        return false;
    }
}

bool VersionManager::loadVersionFromFile(const std::string& device_name, const std::string& version_id, ConfigVersion& version) const {
    try {
        std::string file_path = getVersionFilePath(device_name, version_id);
        std::ifstream file(file_path);
        
        if (!file.is_open()) {
            return false;
        }
        
        json j;
        file >> j;
        
        version.version_id = j["version_id"];
        version.description = j["description"];
        version.author = j["author"];
        version.checksum = j["checksum"];
        version.metadata = j["metadata"];
        
        auto timestamp_ms = j["timestamp"].get<int64_t>();
        version.timestamp = std::chrono::system_clock::time_point(
            std::chrono::milliseconds(timestamp_ms));
        
        std::string content = j["config_content"];
        
        if (j.contains("encrypted") && j["encrypted"]) {
            content = decryptContent(content);
        }
        if (j.contains("compressed") && j["compressed"]) {
            content = decompressContent(content);
        }
        
        version.config_content = content;
        
        return true;
    } catch (const std::exception& e) {
        return false;
    }
}

std::vector<std::string> VersionManager::splitIntoLines(const std::string& content) const {
    std::vector<std::string> lines;
    std::stringstream ss(content);
    std::string line;
    
    while (std::getline(ss, line)) {
        lines.push_back(line);
    }
    
    return lines;
}

ConfigDiff VersionManager::calculateDiff(const std::string& old_config, const std::string& new_config) const {
    ConfigDiff diff;
    
    std::vector<std::string> old_lines = splitIntoLines(old_config);
    std::vector<std::string> new_lines = splitIntoLines(new_config);
    
    // Implémentation simplifiée de diff (dans un vrai projet, utiliser un algorithme plus sophistiqué)
    std::set<std::string> old_set(old_lines.begin(), old_lines.end());
    std::set<std::string> new_set(new_lines.begin(), new_lines.end());
    
    // Lignes ajoutées
    for (const auto& line : new_lines) {
        if (old_set.find(line) == old_set.end()) {
            diff.added_lines.push_back(line);
        }
    }
    
    // Lignes supprimées
    for (const auto& line : old_lines) {
        if (new_set.find(line) == new_set.end()) {
            diff.removed_lines.push_back(line);
        }
    }
    
    // Générer le résumé
    std::stringstream summary;
    summary << "Lignes ajoutées: " << diff.added_lines.size() 
            << ", Lignes supprimées: " << diff.removed_lines.size();
    diff.summary = summary.str();
    
    return diff;
}

// Méthodes de compression/chiffrement (implémentations simplifiées)
std::string VersionManager::compressContent(const std::string& content) const {
    // Implémentation simplifiée - dans un vrai projet, utiliser zlib ou similaire
    return content;
}

std::string VersionManager::decompressContent(const std::string& compressed_content) const {
    // Implémentation simplifiée
    return compressed_content;
}

std::string VersionManager::encryptContent(const std::string& content) const {
    // Implémentation simplifiée - dans un vrai projet, utiliser AES ou similaire
    return content;
}

std::string VersionManager::decryptContent(const std::string& encrypted_content) const {
    // Implémentation simplifiée
    return encrypted_content;
}