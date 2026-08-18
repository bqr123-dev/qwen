#pragma once

#include <glm/glm.hpp>
#include <string>

namespace pyro {

/**
 * @brief OpenGL-based Renderer
 */
class Renderer {
public:
    Renderer();
    ~Renderer();
    
    bool initialize(int width, int height);
    void shutdown();
    
    void beginFrame();
    void endFrame();
    
    // Camera
    void setCamera(const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);
    
    // Render a simple cube (placeholder)
    void renderCube(const glm::mat4& modelMatrix, const glm::vec3& color);
    
    void clearScreen(float r = 0.1f, float g = 0.1f, float b = 0.1f);
    
private:
    unsigned int m_vao;
    unsigned int m_vbo;
    unsigned int m_shaderProgram;
    
    int m_width;
    int m_height;
};

} // namespace pyro
