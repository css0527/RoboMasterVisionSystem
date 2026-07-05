#include "core/utils/config_loader.hpp"
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

namespace ConfigLoader {

    YAML::Node loadConfig(const std::string& configDir) {
        YAML::Node combinedConfig;

        for (const auto& entry : fs::directory_iterator(configDir)) {
            if (entry.path().extension() == ".yaml" || entry.path().extension() == ".yml") {
                try {
                    YAML::Node fileConfig = YAML::LoadFile(entry.path().string());
                    // Merge nodes (shallow merge, deeper merging might require custom logic)
                    for (const auto& kv : fileConfig) {
                         combinedConfig[kv.first.as<std::string>()] = kv.second;
                    }
                    std::cout << "Loaded config: " << entry.path().filename() << std::endl;
                } catch (const YAML::Exception& e) {
                    std::cerr << "Error loading config file " << entry.path().string() << ": " << e.what() << std::endl;
                }
            }
        }
        return combinedConfig;
    }

    template<typename T>
    T getValue(const YAML::Node& node, const std::string& key, const T& defaultValue) {
        if (node[key]) {
            try {
                return node[key].as<T>();
            } catch (const YAML::BadConversion& e) {
                std::cerr << "Config key '" << key << "' has wrong type, using default." << std::endl;
                return defaultValue;
            }
        }
        return defaultValue;
    }

    // Explicit instantiation for common types
    template int getValue<int>(const YAML::Node&, const std::string&, const int&);
    template double getValue<double>(const YAML::Node&, const std::string&, const double&);
    template std::string getValue<std::string>(const YAML::Node&, const std::string&, const std::string&);

} // namespace ConfigLoader
