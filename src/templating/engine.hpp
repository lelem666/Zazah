#pragma once
#include <string>
#include <unordered_map>
#include <regex>

namespace tpl {

inline std::string renderTemplate(const std::string& tpl,
                                  const std::unordered_map<std::string, std::string>& params) {
    std::string out = tpl;
    // Remplace {{key}} par valeur. Simple, non récursif.
    // Implémentation directe sans regex: remplacements exacts {{key}}
    // Implémentation simple
    for (const auto& kv : params) {
        std::string needle = "{{" + kv.first + "}}";
        size_t pos = 0;
        while ((pos = out.find(needle, pos)) != std::string::npos) {
            out.replace(pos, needle.size(), kv.second);
            pos += kv.second.size();
        }
    }
    return out;
}

} // namespace tpl
