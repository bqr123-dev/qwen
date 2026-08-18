#pragma once

namespace pyro {

/**
 * @brief PhysicsWorld using Bullet Physics (placeholder)
 */
class PhysicsWorld {
public:
    PhysicsWorld();
    ~PhysicsWorld();
    
    bool initialize();
    void shutdown();
    
    void stepSimulation(float deltaTime);
    
    // Placeholder for rigid body creation
    void* createRigidBody(void* shape, const float* position, const float* rotation);
    
private:
    void* m_dynamicsWorld = nullptr; // Bullet btDiscreteDynamicsWorld*
    void* m_dispatcher = nullptr;
    void* m_collisionConfiguration = nullptr;
    void* m_broadphase = nullptr;
};

} // namespace pyro
