#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/gil.h>
#include "pyro/Engine.h"
#include "pyro/GameObject.h"

namespace py = pybind11;

// Python wrapper for GameObject
class PyGameObject {
public:
    PyGameObject(pyro::GameObject* cppObj) : m_cppObject(cppObj) {}
    
    void set_position(float x, float y, float z) {
        m_cppObject->setPosition({x, y, z});
    }
    
    py::tuple get_position() {
        auto pos = m_cppObject->getPosition();
        return py::make_tuple(pos.x, pos.y, pos.z);
    }
    
    void set_rotation(float x, float y, float z) {
        m_cppObject->setRotation({x, y, z});
    }
    
    void set_scale(float x, float y, float z) {
        m_cppObject->setScale({x, y, z});
    }
    
    std::string get_name() const {
        return "GameObject"; // Simplified
    }
    
private:
    pyro::GameObject* m_cppObject;
};

// Python wrapper for Engine
class PyEngine {
public:
    static PyEngine& get_instance() {
        static PyEngine instance;
        return instance;
    }
    
    bool initialize(int width = 1280, int height = 720, const std::string& title = "PyroEngine") {
        return pyro::Engine::getInstance().initialize(width, height, title);
    }
    
    void run() {
        pyro::Engine::getInstance().run();
    }
    
    void stop() {
        pyro::Engine::getInstance().stop();
    }
    
    float get_delta_time() const {
        return pyro::Engine::getInstance().getDeltaTime();
    }
    
    float get_time() const {
        return pyro::Engine::getInstance().getTime();
    }
    
private:
    PyEngine() = default;
};

PYBIND11_MODULE(PyroBindings, m) {
    m.doc() = "PyroEngine Python Bindings - C++ game engine with Python scripting";
    
    // Engine binding
    py::class_<PyEngine>(m, "Engine")
        .def_static("get_instance", &PyEngine::get_instance, py::return_value_policy::reference)
        .def("initialize", &PyEngine::initialize)
        .def("run", &PyEngine::run)
        .def("stop", &PyEngine::stop)
        .def_property_readonly("delta_time", &PyEngine::get_delta_time)
        .def_property_readonly("time", &PyEngine::get_time);
    
    // GameObject binding
    py::class_<PyGameObject>(m, "GameObject")
        .def(py::init<pyro::GameObject*>())
        .def("set_position", &PyGameObject::set_position)
        .def("get_position", &PyGameObject::get_position)
        .def("set_rotation", &PyGameObject::set_rotation)
        .def("set_scale", &PyGameObject::set_scale)
        .def_readonly("name", &PyGameObject::get_name);
    
    // Helper function to create a GameObject from Python
    m.def("create_game_object", [](const std::string& name) -> PyGameObject* {
        auto* cppObj = new pyro::GameObject(name);
        return new PyGameObject(cppObj);
    }, "Create a new GameObject");
}
