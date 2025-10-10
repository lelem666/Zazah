#pragma once
#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <stdexcept>

namespace versioning {

struct Version { int major=0, minor=1, patch=0; };

class Registry {
public:
    explicit Registry(std::filesystem::path path): path_(std::move(path)) {
        std::error_code ec;
        std::filesystem::create_directories(path_.parent_path(), ec);
        if (!std::filesystem::exists(path_)) {
            write({0,1,0});
        }
        version_ = read();
    }

    void bumpMajor() { version_.major++; version_.minor = 0; version_.patch = 0; write(version_); }
    void bumpMinor() { version_.minor++; version_.patch = 0; write(version_); }
    void bumpPatch() { version_.patch++; write(version_); }

    std::string getVersionString() const {
        return std::to_string(version_.major) + "." + std::to_string(version_.minor) + "." + std::to_string(version_.patch);
    }

private:
    Version read() {
        std::ifstream in(path_);
        if (!in.is_open()) throw std::runtime_error("Cannot open version file");
        int maj=0, min=1, pat=0;
        char dot;
        // format simple "MAJOR.MINOR.PATCH" si JSON absent
        std::string content;
        std::ostringstream ss; ss << in.rdbuf(); content = ss.str();
        if (content.find('{') == std::string::npos) {
            std::istringstream vs(content);
            if (vs >> maj >> dot >> min >> dot >> pat) {
                return {maj,min,pat};
            }
        }
        // JSON minimal: {"major":0,"minor":1,"patch":0}
        auto findNum = [&](const std::string& key)->int{
            auto pos = content.find("\""+key+"\"");
            if (pos==std::string::npos) return 0;
            pos = content.find(':', pos);
            if (pos==std::string::npos) return 0;
            size_t end = content.find_first_of(",}\n", pos+1);
            return std::stoi(content.substr(pos+1, end-pos-1));
        };
        return {findNum("major"), findNum("minor"), findNum("patch")};
    }

    void write(const Version& v) {
        std::ofstream out(path_);
        if (!out.is_open()) throw std::runtime_error("Cannot write version file");
        out << "{\n  \"major\": " << v.major << ",\n  \"minor\": " << v.minor << ",\n  \"patch\": " << v.patch << "\n}\n";
    }

    std::filesystem::path path_;
    Version version_;
};

} // namespace versioning
