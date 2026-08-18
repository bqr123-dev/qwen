#include "pyro/Engine.h"
#include <iostream>

/**
 * PyroEngine Demo Application
 * 
 * This is a simple demo that shows how to use the engine.
 * In production, this would be replaced by an editor or launcher.
 */

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "  PyroEngine v0.1.0 - Demo Application" << std::endl;
    std::cout << "========================================" << std::endl;
    
    // Initialize the engine
    auto& engine = pyro::Engine::getInstance();
    
    if (!engine.initialize(1280, 720, "PyroEngine Demo")) {
        std::cerr << "Failed to initialize engine!" << std::endl;
        return 1;
    }
    
    // Load a Python script (if available)
    // engine.executePythonScript("examples/python_scripts/player_controller.py");
    
    std::cout << "\nStarting game loop..." << std::endl;
    std::cout << "Press Ctrl+C to exit\n" << std::endl;
    
    // Run the game loop
    engine.run();
    
    // Shutdown
    engine.shutdown();
    
    std::cout << "\nDemo completed successfully!" << std::endl;
    return 0;
}
