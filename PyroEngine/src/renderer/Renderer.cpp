#include "pyro/Renderer.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>

namespace pyro {

Renderer::Renderer() : m_vao(0), m_vbo(0), m_shaderProgram(0), m_width(0), m_height(0) {}

Renderer::~Renderer() {
    shutdown();
}

bool Renderer::initialize(int width, int height) {
    m_width = width;
    m_height = height;
    
    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "[Renderer] Failed to initialize GLFW" << std::endl;
        return false;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    GLFWwindow* window = glfwCreateWindow(width, height, "PyroEngine", nullptr, nullptr);
    if (!window) {
        std::cerr << "[Renderer] Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }
    
    glfwMakeContextCurrent(window);
    
    // Initialize GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "[Renderer] Failed to initialize GLEW" << std::endl;
        return false;
    }
    
    std::cout << "[Renderer] OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    
    // Setup vertex data for a simple cube (placeholder)
    float vertices[] = {
        // positions          // colors
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f
    };
    
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    
    // Simple shader program (placeholder - would load from files in production)
    const char* vertexShaderSource = R"(
        #version 450 core
        layout(location = 0) in vec3 aPos;
        layout(location = 1) in vec3 aColor;
        out vec3 vColor;
        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;
        void main() {
            gl_Position = projection * view * model * vec4(aPos, 1.0);
            vColor = aColor;
        }
    )";
    
    const char* fragmentShaderSource = R"(
        #version 450 core
        in vec3 vColor;
        out vec4 FragColor;
        void main() {
            FragColor = vec4(vColor, 1.0);
        }
    )";
    
    // Compile shaders (simplified - error handling omitted for brevity)
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
    glCompileShader(vertexShader);
    
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);
    glCompileShader(fragmentShader);
    
    m_shaderProgram = glCreateProgram();
    glAttachShader(m_shaderProgram, vertexShader);
    glAttachShader(m_shaderProgram, fragmentShader);
    glLinkProgram(m_shaderProgram);
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    
    std::cout << "[Renderer] Initialized successfully!" << std::endl;
    return true;
}

void Renderer::shutdown() {
    if (m_vao != 0) {
        glDeleteVertexArrays(1, &m_vao);
    }
    if (m_vbo != 0) {
        glDeleteBuffers(1, &m_vbo);
    }
    if (m_shaderProgram != 0) {
        glDeleteProgram(m_shaderProgram);
    }
    
    glfwTerminate();
    std::cout << "[Renderer] Shutdown complete." << std::endl;
}

void Renderer::beginFrame() {
    // Per-frame setup
}

void Renderer::endFrame() {
    // Swap buffers and poll events (would need window reference in production)
}

void Renderer::setCamera(const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix) {
    glUseProgram(m_shaderProgram);
    int viewLoc = glGetUniformLocation(m_shaderProgram, "view");
    int projLoc = glGetUniformLocation(m_shaderProgram, "projection");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &viewMatrix[0][0]);
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projectionMatrix[0][0]);
}

void Renderer::renderCube(const glm::mat4& modelMatrix, const glm::vec3& color) {
    glUseProgram(m_shaderProgram);
    int modelLoc = glGetUniformLocation(m_shaderProgram, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, &modelMatrix[0][0]);
    
    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLES, 0, 36); // Assuming indexed drawing in production
}

void Renderer::clearScreen(float r, float g, float b) {
    glClearColor(r, g, b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

} // namespace pyro
