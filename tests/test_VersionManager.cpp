#include <gtest/gtest.h>
#include "VersionManager.h"
#include <filesystem>
#include <fstream>
#include <thread>
#include <iomanip>

namespace fs = std::filesystem;

class VersionManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        test_storage_path = "./test_versions";
        version_manager = std::make_unique<VersionManager>(test_storage_path);
        
        // Nettoyer le répertoire de test s'il existe
        if (fs::exists(test_storage_path)) {
            fs::remove_all(test_storage_path);
        }
    }
    
    void TearDown() override {
        // Nettoyer après les tests
        if (fs::exists(test_storage_path)) {
            fs::remove_all(test_storage_path);
        }
    }

    std::unique_ptr<VersionManager> version_manager;
    std::string test_storage_path;
};

TEST_F(VersionManagerTest, SaveAndLoadVersion) {
    std::string device_name = "TEST-SW-01";
    std::string config = "hostname TEST-SW-01\ninterface GigabitEthernet0/1\n no shutdown\n";
    std::string description = "Configuration de test";
    std::string author = "TestUser";
    
    // Sauvegarder une version
    std::string version_id = version_manager->saveVersion(device_name, config, description, author);
    EXPECT_FALSE(version_id.empty());
    
    // Charger la version
    std::string loaded_config;
    bool success = version_manager->loadVersion(device_name, version_id, loaded_config);
    EXPECT_TRUE(success);
    EXPECT_EQ(loaded_config, config);
}

TEST_F(VersionManagerTest, ListVersions) {
    std::string device_name = "TEST-SW-01";
    
    // Sauvegarder plusieurs versions
    std::string version1 = version_manager->saveVersion(device_name, "config1", "Version 1", "User1");
    std::string version2 = version_manager->saveVersion(device_name, "config2", "Version 2", "User2");
    std::string version3 = version_manager->saveVersion(device_name, "config3", "Version 3", "User1");
    
    EXPECT_FALSE(version1.empty());
    EXPECT_FALSE(version2.empty());
    EXPECT_FALSE(version3.empty());
    
    // Lister les versions
    auto versions = version_manager->listVersions(device_name);
    EXPECT_EQ(versions.size(), 3);
    
    // Vérifier que les versions sont triées par timestamp (plus récent en premier)
    EXPECT_GE(versions[0].timestamp, versions[1].timestamp);
    EXPECT_GE(versions[1].timestamp, versions[2].timestamp);
}

TEST_F(VersionManagerTest, GetLatestVersion) {
    std::string device_name = "TEST-SW-01";
    
    // Sauvegarder plusieurs versions
    version_manager->saveVersion(device_name, "config1", "Version 1", "User1");
    std::this_thread::sleep_for(std::chrono::milliseconds(10)); // Assurer un timestamp différent
    version_manager->saveVersion(device_name, "config2", "Version 2", "User2");
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    std::string latest_version_id = version_manager->saveVersion(device_name, "config3", "Latest Version", "User3");
    
    ConfigVersion latest = version_manager->getLatestVersion(device_name);
    EXPECT_EQ(latest.version_id, latest_version_id);
    EXPECT_EQ(latest.description, "Latest Version");
    EXPECT_EQ(latest.author, "User3");
}

TEST_F(VersionManagerTest, SearchVersions) {
    std::string device_name = "TEST-SW-01";
    
    // Sauvegarder des versions avec différentes descriptions et auteurs
    version_manager->saveVersion(device_name, "config1", "Initial configuration", "admin");
    version_manager->saveVersion(device_name, "config2", "VLAN configuration", "network_admin");
    version_manager->saveVersion(device_name, "config3", "Security update", "admin");
    version_manager->saveVersion(device_name, "config4", "Interface configuration", "junior_admin");
    
    // Rechercher par description
    auto vlan_versions = version_manager->searchVersions(device_name, "VLAN");
    EXPECT_EQ(vlan_versions.size(), 1);
    EXPECT_EQ(vlan_versions[0].description, "VLAN configuration");
    
    // Rechercher par auteur
    auto admin_versions = version_manager->searchVersions(device_name, "admin");
    EXPECT_GE(admin_versions.size(), 2); // Au moins "admin" et "network_admin"
    
    // Rechercher par terme inexistant
    auto empty_result = version_manager->searchVersions(device_name, "inexistant");
    EXPECT_TRUE(empty_result.empty());
}

TEST_F(VersionManagerTest, DeleteVersion) {
    std::string device_name = "TEST-SW-01";
    std::string config = "test config";
    
    // Sauvegarder une version
    std::string version_id = version_manager->saveVersion(device_name, config, "Test", "User");
    EXPECT_FALSE(version_id.empty());
    
    // Vérifier qu'elle existe
    auto versions_before = version_manager->listVersions(device_name);
    EXPECT_EQ(versions_before.size(), 1);
    
    // Supprimer la version
    bool success = version_manager->deleteVersion(device_name, version_id);
    EXPECT_TRUE(success);
    
    // Vérifier qu'elle n'existe plus
    auto versions_after = version_manager->listVersions(device_name);
    EXPECT_TRUE(versions_after.empty());
}

TEST_F(VersionManagerTest, CompareVersions) {
    std::string device_name = "TEST-SW-01";
    
    std::string config1 = "hostname TEST-SW-01\ninterface GigabitEthernet0/1\n";
    std::string config2 = "hostname TEST-SW-01\ninterface GigabitEthernet0/1\ninterface GigabitEthernet0/2\n";
    
    std::string version1_id = version_manager->saveVersion(device_name, config1, "Version 1", "User");
    std::string version2_id = version_manager->saveVersion(device_name, config2, "Version 2", "User");
    
    ConfigDiff diff = version_manager->compareVersions(device_name, version1_id, version2_id);
    
    EXPECT_FALSE(diff.summary.empty());
    // La version 2 devrait avoir une ligne ajoutée
    EXPECT_FALSE(diff.added_lines.empty());
}

TEST_F(VersionManagerTest, GetVersionStatistics) {
    std::string device_name = "TEST-SW-01";
    
    // Sauvegarder plusieurs versions avec différents auteurs
    version_manager->saveVersion(device_name, "config1", "Version 1", "admin");
    version_manager->saveVersion(device_name, "config2", "Version 2", "admin");
    version_manager->saveVersion(device_name, "config3", "Version 3", "user");
    
    auto stats = version_manager->getVersionStatistics(device_name);
    
    EXPECT_EQ(stats["total_versions"], 3);
    EXPECT_EQ(stats["unique_authors"], 2);
    EXPECT_GE(stats["days_since_first_version"], 0);
}

TEST_F(VersionManagerTest, GenerateVersionReport) {
    std::string device_name = "TEST-SW-01";
    
    version_manager->saveVersion(device_name, "config1", "Initial config", "admin");
    version_manager->saveVersion(device_name, "config2", "Updated config", "user");
    
    std::string report = version_manager->generateVersionReport(device_name);
    
    EXPECT_FALSE(report.empty());
    EXPECT_NE(report.find("RAPPORT DE VERSIONS"), std::string::npos);
    EXPECT_NE(report.find(device_name), std::string::npos);
    EXPECT_NE(report.find("Nombre total de versions: 2"), std::string::npos);
}

TEST_F(VersionManagerTest, ArchiveOldVersions) {
    std::string device_name = "TEST-SW-01";
    
    // Créer 5 versions
    for (int i = 1; i <= 5; ++i) {
        version_manager->saveVersion(device_name, "config" + std::to_string(i), 
                                   "Version " + std::to_string(i), "user");
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    // Vérifier qu'on a 5 versions
    auto versions_before = version_manager->listVersions(device_name);
    EXPECT_EQ(versions_before.size(), 5);
    
    // Archiver en gardant seulement 3 versions
    version_manager->archiveOldVersions(device_name, 3);
    
    // Vérifier qu'on a maintenant 3 versions
    auto versions_after = version_manager->listVersions(device_name);
    EXPECT_EQ(versions_after.size(), 3);
}

TEST_F(VersionManagerTest, LoadNonExistentVersion) {
    std::string device_name = "TEST-SW-01";
    std::string config;
    
    bool success = version_manager->loadVersion(device_name, "non-existent-id", config);
    EXPECT_FALSE(success);
}

TEST_F(VersionManagerTest, DeleteNonExistentVersion) {
    std::string device_name = "TEST-SW-01";
    
    bool success = version_manager->deleteVersion(device_name, "non-existent-id");
    EXPECT_FALSE(success);
}

TEST_F(VersionManagerTest, EmptyDeviceVersions) {
    std::string device_name = "EMPTY-DEVICE";
    
    auto versions = version_manager->listVersions(device_name);
    EXPECT_TRUE(versions.empty());
    
    auto latest = version_manager->getLatestVersion(device_name);
    EXPECT_TRUE(latest.version_id.empty());
}