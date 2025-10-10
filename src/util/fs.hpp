#pragma once
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace fsu {

inline std::string readFile(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) throw std::runtime_error("Cannot open file: " + path);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

inline void writeFile(const std::string& path, const std::string& content) {
    std::ofstream out(path);
    if (!out.is_open()) throw std::runtime_error("Cannot write file: " + path);
    out << content;
}

} // namespace fsu
