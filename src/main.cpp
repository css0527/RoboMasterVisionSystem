#include "pipeline/main_pipeline.hpp"
#include <iostream>
#include <signal.h> // For signal handling

volatile bool keep_running = true;

void signal_handler(int s) {
    std::cout << "\nCaught signal " << s << ", stopping pipeline..." << std::endl;
    keep_running = false;
}

int main() {
    signal(SIGINT, signal_handler);

    // Load configuration
    YAML::Node config = ConfigLoader::loadConfig("config/");

    // Create and start the pipeline
    MainPipeline pipeline(config);
    
    if (!pipeline.initialize()) {
        std::cerr << "Failed to initialize pipeline." << std::endl;
        return -1;
    }

    pipeline.start();

    // Main loop
    while (keep_running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Brief sleep
    }

    pipeline.stop();
    std::cout << "Pipeline stopped." << std::endl;
    return 0;
}
