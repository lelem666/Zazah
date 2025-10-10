#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <filesystem>
#include <stdexcept>

#include "util/cli.hpp"
#include "util/fs.hpp"
#include "templating/engine.hpp"
#include "validation/validator.hpp"
#include "versioning/registry.hpp"

using namespace std;

static void printUsage(const char* prog) {
    cout << "Usage: " << prog << " generate --vendor <cisco|juniper> --type <switch|router> --params key=val[,key=val...] --out <file>\n";
    cout << "       " << prog << " validate --file <config-file> --vendor <cisco|juniper>\n";
    cout << "       " << prog << " version --bump <major|minor|patch>\n";
}

int main(int argc, char** argv) {
    try {
        if (argc < 2) {
            printUsage(argv[0]);
            return 1;
        }

        string command = argv[1];
        if (command == "--help" || command == "-h") {
            printUsage(argv[0]);
            return 0;
        }

        if (command == "generate") {
            unordered_map<string, string> opts = cli::parseArgs(argc - 2, argv + 2);
            string vendor = cli::getRequired(opts, "vendor");
            string type = cli::getRequired(opts, "type");
            string paramsCsv = cli::getRequired(opts, "params");
            string outPath = cli::getRequired(opts, "out");

            auto params = cli::parseKeyValueCsv(paramsCsv);

            string templateDir = (filesystem::path("templates") / vendor).string();
            string templateName = type + ".tmpl";
            string templatePath = (filesystem::path(templateDir) / templateName).string();

            string tpl = fsu::readFile(templatePath);
            string rendered = tpl::renderTemplate(tpl, params);

            // Validation basique via règle par vendor
            auto validator = validation::makeValidator(vendor);
            auto result = validator->validate(rendered);
            if (!result.ok) {
                cerr << "Validation failed: " << result.message << "\n";
                return 2;
            }

            fsu::writeFile(outPath, rendered);
            cout << "Configuration générée: " << outPath << "\n";
            return 0;
        } else if (command == "validate") {
            unordered_map<string, string> opts = cli::parseArgs(argc - 2, argv + 2);
            string vendor = cli::getRequired(opts, "vendor");
            string file = cli::getRequired(opts, "file");

            string content = fsu::readFile(file);
            auto validator = validation::makeValidator(vendor);
            auto result = validator->validate(content);
            if (!result.ok) {
                cerr << "Validation failed: " << result.message << "\n";
                return 2;
            }
            cout << "Validation OK\n";
            return 0;
        } else if (command == "version") {
            unordered_map<string, string> opts = cli::parseArgs(argc - 2, argv + 2);
            string bump = cli::getRequired(opts, "bump");
            auto reg = versioning::Registry{filesystem::path(".netcfg") / "version.json"};
            if (bump == "major") reg.bumpMajor();
            else if (bump == "minor") reg.bumpMinor();
            else if (bump == "patch") reg.bumpPatch();
            else throw runtime_error("Invalid bump type");
            cout << "Nouvelle version: " << reg.getVersionString() << "\n";
            return 0;
        } else {
            printUsage(argv[0]);
            return 1;
        }
    } catch (const exception& ex) {
        cerr << "Erreur: " << ex.what() << "\n";
        return 1;
    }
}
