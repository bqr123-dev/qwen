#pragma once

#include <string>
#include <vector>
#include <memory>
#include <functional>

namespace pyro {

// Forward declarations
class GameObject;
class Scene;
class Renderer;
class PhysicsWorld;

/**
 * @brief Main Engine singleton class
 * Manages the game loop, subsystems, and Python interpreter
 */
class Engine {
public:
    static Engine& getInstance();
    
    bool initialize(int width = 1280, int height = 720, const std::string& title = "PyroEngine");
    void shutdown();
    
    void run();
    void stop();
    
    // Subsystem accessors
    Renderer* getRenderer() { return m_renderer.get(); }
    PhysicsWorld* getPhysicsWorld() { return m_physicsWorld.get(); }
    
    // Scene management
    Scene* getCurrentScene() { return m_currentScene.get(); }
    void loadScene(const std::string& sceneName);
    
    // Time management
    float getDeltaTime() const { return m_deltaTime; }
    float getTime() const { return m_time; }
    
    // Python integration
    void executePythonScript(const std::string& scriptPath);
    void registerGameObject(GameObject* obj);
    
private:
    Engine() = default;
    ~Engine() = default;
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;
    
    void processInput();
    void update(float deltaTime);
    void render();
    
    bool m_running = false;
    float m_deltaTime = 0.0f;
    float m_time = 0.0f;
    
    std::unique_ptr<Renderer> m_renderer;
    std::unique_ptr<PhysicsWorld> m_physicsWorld;
    std::unique_ptr<Scene> m_currentScene;
    
    // Python interpreter state (opaque pointer)
    void* m_pythonInterpreter = nullptr;
};

} // namespace pyro
