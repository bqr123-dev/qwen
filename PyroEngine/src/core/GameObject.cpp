#include "pyro/GameObject.h"
#include <iostream>

namespace pyro {

GameObject::GameObject(const std::string& name) : m_name(name) {}

GameObject::~GameObject() {
    onDestroy();
}

void GameObject::setPosition(const glm::vec3& pos) {
    m_position = pos;
}

void GameObject::setRotation(const glm::vec3& rot) {
    m_rotation = rot;
}

void GameObject::setScale(const glm::vec3& scale) {
    m_scale = scale;
}

void GameObject::setScript(const std::string& scriptName) {
    m_scriptComponent = std::make_shared<ScriptComponent>(scriptName);
    m_scriptComponent->setOwner(this);
}

void GameObject::start() {
    for (auto& [type, component] : m_components) {
        component->onStart();
    }
    
    if (m_scriptComponent) {
        m_scriptComponent->onStart();
    }
}

void GameObject::update(float deltaTime) {
    for (auto& [type, component] : m_components) {
        component->onUpdate(deltaTime);
    }
    
    if (m_scriptComponent) {
        m_scriptComponent->onUpdate(deltaTime);
    }
}

void GameObject::onDestroy() {
    if (m_scriptComponent) {
        m_scriptComponent->onDestroy();
    }
    
    for (auto& [type, component] : m_components) {
        component->onDestroy();
    }
}

// ScriptComponent implementation
ScriptComponent::ScriptComponent(const std::string& scriptName) : m_scriptName(scriptName) {}

void ScriptComponent::onStart() {
    std::cout << "[ScriptComponent] Starting script: " << m_scriptName << std::endl;
    // Python interpreter will create the actual Python object here
}

void ScriptComponent::onUpdate(float deltaTime) {
    if (m_initialized && m_pythonScriptObject) {
        // Call Python update method
        // This would use the PythonInterpreter to call the method
    }
}

void ScriptComponent::onDestroy() {
    std::cout << "[ScriptComponent] Destroying script: " << m_scriptName << std::endl;
}

void ScriptComponent::callPythonMethod(const std::string& methodName) {
    // Delegate to PythonInterpreter
}

} // namespace pyro
