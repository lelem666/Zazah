#pragma once
#include <memory>
#include <string>
#include <vector>

namespace validation {

struct Result {
    bool ok;
    std::string message;
};

class Validator {
public:
    virtual ~Validator() = default;
    virtual Result validate(const std::string& config) const = 0;
};

class CiscoValidator : public Validator {
public:
    Result validate(const std::string& config) const override {
        // Règles basiques: doit contenir hostname et interface au moins une fois.
        if (config.find("hostname") == std::string::npos) return {false, "Cisco: 'hostname' manquant"};
        if (config.find("interface") == std::string::npos) return {false, "Cisco: 'interface' manquant"};
        return {true, "OK"};
    }
};

class JuniperValidator : public Validator {
public:
    Result validate(const std::string& config) const override {
        // Règles basiques: doit contenir host-name dans system et "interfaces".
        // On assouplit: on accepte la présence de "host-name" n'importe où dans le bloc.
        if (config.find("host-name") == std::string::npos) return {false, "Juniper: 'host-name' manquant"};
        if (config.find("interfaces") == std::string::npos) return {false, "Juniper: 'interfaces' manquant"};
        return {true, "OK"};
    }
};

inline std::unique_ptr<Validator> makeValidator(const std::string& vendor) {
    if (vendor == "cisco") return std::make_unique<CiscoValidator>();
    if (vendor == "juniper") return std::make_unique<JuniperValidator>();
    throw std::runtime_error("Unsupported vendor: " + vendor);
}

} // namespace validation
