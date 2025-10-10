#pragma once
#include <string>
#include <vector>
#include <map>
#include <chrono>

struct ConfigVersion {
    std::string version_id;
    std::string description;
    std::string author;
    std::chrono::system_clock::time_point timestamp;
    std::string config_content;
    std::string checksum;
    std::map<std::string, std::string> metadata;
};

struct ConfigDiff {
    std::vector<std::string> added_lines;
    std::vector<std::string> removed_lines;
    std::vector<std::pair<std::string, std::string>> modified_lines; // old, new
    std::string summary;
};

class VersionManager {
public:
    VersionManager(const std::string& storage_path = "./config_versions");
    ~VersionManager() = default;

    // Gestion des versions
    std::string saveVersion(const std::string& device_name, const std::string& config,
                           const std::string& description, const std::string& author = "system");
    bool loadVersion(const std::string& device_name, const std::string& version_id, std::string& config);
    bool deleteVersion(const std::string& device_name, const std::string& version_id);
    
    // Listage et recherche
    std::vector<ConfigVersion> listVersions(const std::string& device_name) const;
    std::vector<ConfigVersion> searchVersions(const std::string& device_name, 
                                            const std::string& search_term) const;
    ConfigVersion getLatestVersion(const std::string& device_name) const;
    ConfigVersion getVersionInfo(const std::string& device_name, const std::string& version_id) const;

    // Comparaison et différences
    ConfigDiff compareVersions(const std::string& device_name, 
                              const std::string& version1_id, 
                              const std::string& version2_id) const;
    ConfigDiff compareWithCurrent(const std::string& device_name, 
                                 const std::string& current_config) const;
    
    // Rollback et restauration
    bool rollbackToVersion(const std::string& device_name, const std::string& version_id);
    std::string createRollbackConfig(const std::string& device_name, const std::string& version_id);
    
    // Gestion des branches (pour des configurations alternatives)
    std::string createBranch(const std::string& device_name, const std::string& branch_name,
                           const std::string& base_version_id = "");
    bool switchToBranch(const std::string& device_name, const std::string& branch_name);
    bool mergeBranch(const std::string& device_name, const std::string& source_branch,
                    const std::string& target_branch = "main");
    std::vector<std::string> listBranches(const std::string& device_name) const;

    // Archivage et nettoyage
    void archiveOldVersions(const std::string& device_name, int keep_count = 10);
    void cleanupVersions(const std::string& device_name, 
                        std::chrono::system_clock::duration max_age);
    
    // Configuration du gestionnaire
    void setStoragePath(const std::string& path);
    void setCompressionEnabled(bool enabled) { compression_enabled_ = enabled; }
    void setEncryptionEnabled(bool enabled) { encryption_enabled_ = enabled; }

    // Statistiques et rapports
    std::map<std::string, int> getVersionStatistics(const std::string& device_name) const;
    std::string generateVersionReport(const std::string& device_name) const;

private:
    std::string storage_path_;
    bool compression_enabled_ = false;
    bool encryption_enabled_ = false;
    
    // Méthodes utilitaires
    std::string generateVersionId() const;
    std::string calculateChecksum(const std::string& content) const;
    std::string getDeviceVersionPath(const std::string& device_name) const;
    std::string getVersionFilePath(const std::string& device_name, const std::string& version_id) const;
    
    bool saveVersionToFile(const ConfigVersion& version, const std::string& device_name);
    bool loadVersionFromFile(const std::string& device_name, const std::string& version_id, ConfigVersion& version) const;
    
    // Compression et chiffrement
    std::string compressContent(const std::string& content) const;
    std::string decompressContent(const std::string& compressed_content) const;
    std::string encryptContent(const std::string& content) const;
    std::string decryptContent(const std::string& encrypted_content) const;
    
    // Différences de configuration
    std::vector<std::string> splitIntoLines(const std::string& content) const;
    ConfigDiff calculateDiff(const std::string& old_config, const std::string& new_config) const;
};