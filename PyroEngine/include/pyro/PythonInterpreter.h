#pragma once

#include <string>

namespace pyro {

class GameObject;

/**
 * @brief PythonInterpreter - embeds CPython and manages script execution
 */
class PythonInterpreter {
public:
    PythonInterpreter();
    ~PythonInterpreter();
    
    bool initialize();
    void shutdown();
    
    // Execute a Python script file
    bool executeScript(const std::string& filePath);
    
    // Execute a Python string
    bool executeString(const std::string& code);
    
    // Create a Python script object for a GameObject
    void* createScriptObject(const std::string& scriptName, GameObject* gameObject);
    
    // Call a method on a Python script object
    void callMethod(void* scriptObject, const std::string& methodName, float deltaTime = 0.0f);
    
    // Register C++ functions to Python
    void registerEngineAPI();
    
private:
    bool m_initialized = false;
};

} // namespace pyro
