# Missing header file that was referenced
#pragma once

namespace pyro {

/**
 * @brief Simple Scene class to manage game objects
 */
class Scene {
public:
    Scene() = default;
    ~Scene() = default;
    
    // In production, this would manage a collection of GameObjects
    // and provide methods to add/remove/query objects
    
private:
    // std::vector<std::unique_ptr<GameObject>> m_objects;
};

} // namespace pyro
