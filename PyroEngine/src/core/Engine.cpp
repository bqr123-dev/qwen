#include "pyro/Engine.h"
#include "pyro/Renderer.h"
#include "pyro/PhysicsWorld.h"
#include "pyro/PythonInterpreter.h"
#include "pyro/GameObject.h"
#include <iostream>
#include <chrono>

namespace pyro {

Engine& Engine::getInstance() {
    static Engine instance;
    return instance;
}

bool Engine::initialize(int width, int height, const std::string& title) {
    std::cout << "[PyroEngine] Initializing engine..." << std::endl;
    
    // Initialize renderer
    m_renderer = std::make_unique<Renderer>();
    if (!m_renderer->initialize(width, height)) {
        std::cerr << "[PyroEngine] Failed to initialize renderer" << std::endl;
        return false;
    }
    
    // Initialize physics world
    m_physicsWorld = std::make_unique<PhysicsWorld>();
    if (!m_physicsWorld->initialize()) {
        std::cerr << "[PyroEngine] Failed to initialize physics world" << std::endl;
        return false;
    }
    
    // Initialize Python interpreter
    m_pythonInterpreter = new PythonInterpreter();
    if (!static_cast<PythonInterpreter*>(m_pythonInterpreter)->initialize()) {
        std::cerr << "[PyroEngine] Failed to initialize Python interpreter" << std::endl;
        return false;
    }
    
    // Register engine API with Python
    static_cast<PythonInterpreter*>(m_pythonInterpreter)->registerEngineAPI();
    
    std::cout << "[PyroEngine] Engine initialized successfully!" << std::endl;
    return true;
}

void Engine::shutdown() {
    std::cout << "[PyroEngine] Shutting down..." << std::endl;
    
    if (m_pythonInterpreter) {
        static_cast<PythonInterpreter*>(m_pythonInterpreter)->shutdown();
        delete m_pythonInterpreter;
        m_pythonInterpreter = nullptr;
    }
    
    if (m_physicsWorld) {
        m_physicsWorld->shutdown();
    }
    
    if (m_renderer) {
        m_renderer->shutdown();
    }
    
    std::cout << "[PyroEngine] Shutdown complete." << std::endl;
}

void Engine::run() {
    m_running = true;
    auto lastTime = std::chrono::high_resolution_clock::now();
    
    std::cout << "[PyroEngine] Starting game loop..." << std::endl;
    
    while (m_running) {
        auto currentTime = std::chrono::high_resolution_clock::now();
        m_deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;
        m_time += m_deltaTime;
        
        processInput();
        update(m_deltaTime);
        render();
    }
}

void Engine::stop() {
    m_running = false;
}

void Engine::processInput() {
    // Placeholder for input handling (GLFW would go here)
}

void Engine::update(float deltaTime) {
    if (m_currentScene) {
        // Update all game objects in the scene
    }
    
    if (m_physicsWorld) {
        m_physicsWorld->stepSimulation(deltaTime);
    }
}

void Engine::render() {
    if (m_renderer) {
        m_renderer->beginFrame();
        m_renderer->clearScreen(0.1f, 0.1f, 0.2f);
        
        // Render scene objects here
        
        m_renderer->endFrame();
    }
}

void Engine::loadScene(const std::string& sceneName) {
    std::cout << "[PyroEngine] Loading scene: " << sceneName << std::endl;
    m_currentScene = std::make_unique<Scene>();
    // Load scene from file or create procedurally
}

void Engine::executePythonScript(const std::string& scriptPath) {
    if (m_pythonInterpreter) {
        static_cast<PythonInterpreter*>(m_pythonInterpreter)->executeScript(scriptPath);
    }
}

void Engine::registerGameObject(GameObject* obj) {
    // Register object with Python interpreter for scripting
    if (m_pythonInterpreter && obj->getScript()) {
        // Bind GameObject to Python
    }
}

} // namespace pyro
