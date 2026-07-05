#ifndef CONFIG_LOADER_HPP
#define CONFIG_LOADER_HPP

#include <yaml-cpp/yaml.h>
#include <string>

namespace ConfigLoader {

    /**
     * @brief Loads the entire configuration tree from a directory containing .yaml files.
     * @param configDir Path to the directory containing configuration files.
     * @return Combined YAML node containing all configurations.
     */
    YAML::Node loadConfig(const std::string& configDir);

    /**
     * @brief Helper to safely get a value from the config node, providing a default if key is missing.
     * @tparam T Type of the value to retrieve.
     * @param node The YAML node to search in.
     * @param key The key path (e.g., "camera.device_id").
     * @param defaultValue Default value if key is not found.
     * @return Retrieved value or default.
     */
    template<typename T>
    T getValue(const YAML::Node& node, const std::string& key, const T& defaultValue);

} // namespace ConfigLoader

#endif // CONFIG_LOADER_HPP
