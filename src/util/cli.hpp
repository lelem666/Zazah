#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <stdexcept>

namespace cli {

inline std::unordered_map<std::string, std::string> parseArgs(int argc, char** argv) {
    std::unordered_map<std::string, std::string> opts;
    for (int i = 0; i < argc; ++i) {
        std::string a = argv[i];
        if (a.rfind("--", 0) == 0) {
            std::string key = a.substr(2);
            if (i + 1 >= argc) throw std::runtime_error("Missing value for option: " + key);
            std::string value = argv[++i];
            opts[key] = value;
        }
    }
    return opts;
}

inline std::string getRequired(const std::unordered_map<std::string, std::string>& opts, const std::string& key) {
    auto it = opts.find(key);
    if (it == opts.end()) throw std::runtime_error("Missing required option: --" + key);
    return it->second;
}

inline std::unordered_map<std::string, std::string> parseKeyValueCsv(const std::string& csv) {
    std::unordered_map<std::string, std::string> out;
    std::string key, value;
    std::string token;
    for (size_t i = 0; i <= csv.size(); ++i) {
        if (i == csv.size() || csv[i] == ',') {
            if (!token.empty()) {
                auto pos = token.find('=');
                if (pos == std::string::npos) throw std::runtime_error("Invalid param token: " + token);
                key = token.substr(0, pos);
                value = token.substr(pos + 1);
                out[key] = value;
                token.clear();
            }
        } else {
            token.push_back(csv[i]);
        }
    }
    return out;
}

} // namespace cli
