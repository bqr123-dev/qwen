cmake_minimum_required(VERSION 3.20)
project(PyroEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find Python 3.12+
find_package(Python 3.12 COMPONENTS Interpreter Development REQUIRED)
find_package(pybind11 CONFIG REQUIRED)

# Find OpenGL
find_package(OpenGL REQUIRED)

# Optional: Find Bullet Physics (comment out if not installed)
# find_package(Bullet REQUIRED)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${Python_INCLUDE_DIRS})

# Core Engine Sources
set(CORE_SOURCES
    src/core/Engine.cpp
    src/core/GameObject.cpp
    src/core/SceneManager.cpp
)

# Renderer Sources (OpenGL)
set(RENDERER_SOURCES
    src/renderer/Renderer.cpp
    src/renderer/Camera.cpp
    src/renderer/Mesh.cpp
    src/renderer/Shader.cpp
)

# Physics Sources (Bullet integration placeholder)
set(PHYSICS_SOURCES
    src/physics/PhysicsWorld.cpp
    src/physics/RigidBody.cpp
)

# Scripting Sources (Python binding setup)
set(SCRIPTING_SOURCES
    src/scripting/PythonInterpreter.cpp
    src/scripting/ScriptComponent.cpp
)

# Create the main engine library
add_library(PyroEngineCore STATIC
    ${CORE_SOURCES}
    ${RENDERER_SOURCES}
    ${PHYSICS_SOURCES}
    ${SCRIPTING_SOURCES}
)

target_link_libraries(PyroEngineCore PUBLIC
    OpenGL::GL
    ${Python_LIBRARIES}
    pybind11::pybind11
    # Bullet::BulletDynamics  # Uncomment when Bullet is available
)

# Python Bindings Module
pybind11_add_module(PyroBindings bindings/pyro_bindings.cpp)
target_link_libraries(PyroBindings PRIVATE PyroEngineCore)

# Example executable (optional test application)
add_executable(PyroDemo src/main_demo.cpp)
target_link_libraries(PyroDemo PRIVATE PyroEngineCore)

# Install rules
install(TARGETS PyroEngineCore PyroBindings
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

message(STATUS "Python Version: ${Python_VERSION}")
message(STATUS "Python Include: ${Python_INCLUDE_DIRS}")
message(STATUS "Python Libraries: ${Python_LIBRARIES}")
