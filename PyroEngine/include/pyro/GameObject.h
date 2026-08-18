#pragma once

#include "pyro/Engine.h"
#include <glm/glm.hpp>
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

namespace pyro {

class Component;
class ScriptComponent;

/**
 * @brief Base GameObject class following ECS pattern
 */
class GameObject {
public:
    GameObject(const std::string& name = "GameObject");
    virtual ~GameObject();
    
    // Transform properties
    void setPosition(const glm::vec3& pos);
    void setRotation(const glm::vec3& rot);
    void setScale(const glm::vec3& scale);
    
    glm::vec3 getPosition() const { return m_position; }
    glm::vec3 getRotation() const { return m_rotation; }
    glm::vec3 getScale() const { return m_scale; }
    
    // Component management
    template<typename T, typename... Args>
    T* addComponent(Args&&... args) {
        static_assert(std::is_base_of<Component, T>::value, "T must derive from Component");
        auto component = std::make_shared<T>(std::forward<Args>(args)...);
        component->setOwner(this);
        m_components[typeid(T).name()] = component;
        return component.get();
    }
    
    template<typename T>
    T* getComponent() {
        auto it = m_components.find(typeid(T).name());
        if (it != m_components.end()) {
            return std::static_pointer_cast<T>(it->second).get();
        }
        return nullptr;
    }
    
    // Scripting
    void setScript(const std::string& scriptName);
    ScriptComponent* getScript() { return m_scriptComponent.get(); }
    
    // Lifecycle
    void start();
    void update(float deltaTime);
    void onDestroy();
    
private:
    std::string m_name;
    glm::vec3 m_position{0.0f};
    glm::vec3 m_rotation{0.0f};
    glm::vec3 m_scale{1.0f};
    
    std::unordered_map<std::string, std::shared_ptr<Component>> m_components;
    std::shared_ptr<ScriptComponent> m_scriptComponent;
};

/**
 * @brief Base Component class
 */
class Component {
public:
    virtual ~Component() = default;
    virtual void onStart() {}
    virtual void onUpdate(float deltaTime) {}
    virtual void onDestroy() {}
    
    void setOwner(GameObject* owner) { m_owner = owner; }
    GameObject* getOwner() const { return m_owner; }
    
protected:
    GameObject* m_owner = nullptr;
};

/**
 * @brief ScriptComponent - bridges C++ GameObject with Python scripts
 */
class ScriptComponent : public Component {
public:
    ScriptComponent(const std::string& scriptName);
    
    void onStart() override;
    void onUpdate(float deltaTime) override;
    void onDestroy() override;
    
    // Called from Python
    void callPythonMethod(const std::string& methodName);
    
private:
    std::string m_scriptName;
    void* m_pythonScriptObject = nullptr; // Opaque pointer to Python object
    bool m_initialized = false;
};

} // namespace pyro
