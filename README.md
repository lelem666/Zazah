# Générateur de Configuration Réseau C++

Un générateur automatique de configurations réseau supportant plusieurs vendors (Cisco, Juniper, Huawei) avec validation syntaxique et gestion des versions.

## Fonctionnalités

### 🚀 Génération Automatique
- **Templates multi-vendors** : Support pour Cisco IOS/NX-OS, Juniper Junos, Huawei VRP/CloudEngine
- **Configuration complète** : Switches, routeurs, firewalls
- **Génération par sections** : Interfaces, VLANs, routage, sécurité
- **Formats de sortie** : Texte, JSON, XML, YAML

### ✅ Validation Avancée
- **Validation syntaxique** : Vérification de la syntaxe selon le vendor
- **Validation logique** : Cohérence des configurations (VLANs, IP, routage)
- **Niveaux de validation** : Basique, Avancé, Strict
- **Rapports détaillés** : Erreurs et avertissements avec localisation

### 📚 Gestion des Versions
- **Historique complet** : Sauvegarde automatique des versions
- **Comparaison** : Différences entre versions (diff)
- **Rollback** : Retour à une version précédente
- **Branches** : Gestion de configurations alternatives
- **Archivage** : Nettoyage automatique des anciennes versions

### 🔧 Templates Personnalisés
- **Templates flexibles** : Support de variables personnalisées
- **Extensions** : Ajout de nouveaux vendors
- **Réutilisabilité** : Bibliothèque de templates

## Installation

### Prérequis
- C++17 ou supérieur
- CMake 3.16+
- nlohmann/json (inclus automatiquement)
- GoogleTest (pour les tests, optionnel)

### Compilation

```bash
# Cloner le projet
git clone <repository-url>
cd NetworkConfigGenerator

# Créer le répertoire de build
mkdir build && cd build

# Configurer avec CMake
cmake ..

# Compiler
make -j$(nproc)

# Exécuter les tests (optionnel)
make test
```

## Utilisation Rapide

### Exemple Simple

```cpp
#include "ConfigGenerator.h"
#include "NetworkDevice.h"

int main() {
    // Créer un switch Cisco
    NetworkDevice switch_device("SW-OFFICE-01", DeviceType::SWITCH, VendorType::CISCO);
    switch_device.setManagementIP("192.168.1.10");
    
    // Ajouter des VLANs
    switch_device.addVLAN({10, "USERS", "VLAN des utilisateurs"});
    switch_device.addVLAN({20, "SERVERS", "VLAN des serveurs"});
    
    // Ajouter des interfaces
    Interface gi01 = {"GigabitEthernet0/1", "", "", "Port utilisateur", true, 10, "access"};
    switch_device.addInterface(gi01);
    
    // Générer la configuration
    ConfigGenerator generator;
    GenerationOptions options;
    options.validate_config = true;
    
    auto result = generator.generateConfiguration(switch_device, options);
    
    if (result.success) {
        std::cout << result.configuration << std::endl;
    }
    
    return 0;
}
```

### Mode Interactif

```bash
# Lancer le mode interactif
./NetworkConfigGenerator --interactive

# Ou mode démonstration
./NetworkConfigGenerator --demo
```

## Vendors Supportés

### Cisco
- **IOS** : Switches et routeurs Catalyst, ISR
- **NX-OS** : Switches Nexus
- **Fonctionnalités** : VLANs, STP, EtherChannel, HSRP, VTP

### Juniper  
- **Junos** : Switches EX, routeurs MX/SRX
- **Fonctionnalités** : VLANs, LAG, VRRP, routing instances

### Huawei
- **VRP** : Switches et routeurs série S, AR
- **CloudEngine** : Switches datacenter
- **Fonctionnalités** : VLANs, Eth-Trunk, VRRP, Stack

## Architecture

```
├── include/                 # Headers
│   ├── ConfigGenerator.h    # Générateur principal
│   ├── NetworkDevice.h      # Modèle d'équipement
│   ├── VendorTemplate.h     # Interface templates
│   ├── ConfigValidator.h    # Validateur
│   ├── VersionManager.h     # Gestionnaire versions
│   └── vendors/             # Templates spécifiques
├── src/                     # Sources
├── tests/                   # Tests unitaires
├── examples/                # Exemples d'utilisation
└── templates/               # Templates personnalisés
```

## Classes Principales

### NetworkDevice
Représente un équipement réseau avec ses propriétés :
- Hostname, type, vendor
- Interfaces, VLANs, routes
- Configuration globale

### ConfigGenerator
Générateur principal avec :
- Génération par vendor
- Validation intégrée
- Gestion des formats de sortie
- Traitement par lot

### VendorTemplate
Interface pour les templates spécifiques :
- Génération de configuration
- Validation syntaxique
- Formatage spécifique

### ConfigValidator
Système de validation avec :
- Règles configurables
- Niveaux de validation
- Rapports détaillés

### VersionManager
Gestion des versions avec :
- Sauvegarde/chargement
- Comparaison et diff
- Archivage automatique

## Exemples Avancés

### Génération Multi-Vendor

```cpp
std::vector<NetworkDevice> devices = {
    {"SW-CISCO", DeviceType::SWITCH, VendorType::CISCO},
    {"RTR-JUNIPER", DeviceType::ROUTER, VendorType::JUNIPER},
    {"SW-HUAWEI", DeviceType::SWITCH, VendorType::HUAWEI}
};

auto results = generator.generateBatchConfiguration(devices, options);
```

### Gestion des Versions

```cpp
auto version_manager = std::make_shared<VersionManager>();
generator.setVersionManager(version_manager);

// Sauvegarde automatique
options.save_version = true;
auto result = generator.generateConfiguration(device, options);

// Comparaison
auto diff = version_manager->compareVersions(device_name, version1, version2);

// Rollback
version_manager->rollbackToVersion(device_name, previous_version);
```

### Validation Personnalisée

```cpp
ConfigValidator validator(ValidationLevel::STRICT);
validator.disableRule("enforce_naming_conventions");
validator.enableRule("validate_security_best_practices");

auto validation_result = validator.validateDevice(device);
```

## Tests

```bash
# Compiler et exécuter tous les tests
cd build
make NetworkConfigGenerator_tests
./tests/NetworkConfigGenerator_tests

# Tests spécifiques
./tests/NetworkConfigGenerator_tests --gtest_filter="NetworkDeviceTest.*"
```

## Contribution

1. Fork le projet
2. Créer une branche feature (`git checkout -b feature/nouvelle-fonctionnalite`)
3. Commit les changements (`git commit -am 'Ajout nouvelle fonctionnalité'`)
4. Push vers la branche (`git push origin feature/nouvelle-fonctionnalite`)
5. Créer une Pull Request

## Roadmap

- [ ] Support HPE/Aruba
- [ ] Templates Ansible
- [ ] Interface web
- [ ] API REST
- [ ] Intégration CI/CD
- [ ] Chiffrement des configurations
- [ ] Support IPv6 complet

## Licence

Ce projet est sous licence MIT. Voir le fichier `LICENSE` pour plus de détails.

## Support

- 📧 Email : support@example.com
- 📖 Documentation : [Wiki](wiki-url)
- 🐛 Issues : [GitHub Issues](issues-url)
- 💬 Discussions : [GitHub Discussions](discussions-url)