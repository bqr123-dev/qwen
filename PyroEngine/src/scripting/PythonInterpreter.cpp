#include "pyro/PythonInterpreter.h"
#include "pyro/GameObject.h"
#include <Python.h>
#include <iostream>

namespace pyro {

PythonInterpreter::PythonInterpreter() {}

PythonInterpreter::~PythonInterpreter() {
    shutdown();
}

bool PythonInterpreter::initialize() {
    std::cout << "[PythonInterpreter] Initializing embedded Python..." << std::endl;
    
    // Initialize Python interpreter
    Py_Initialize();
    
    // Check if Python is initialized correctly
    if (!Py_IsInitialized()) {
        std::cerr << "[PythonInterpreter] Failed to initialize Python" << std::endl;
        return false;
    }
    
    // Add current directory to Python path
    PyRun_SimpleString("import sys");
    PyRun_SimpleString("sys.path.append('.')");
    PyRun_SimpleString("sys.path.append('./examples/python_scripts')");
    
    m_initialized = true;
    std::cout << "[PythonInterpreter] Python " << PY_MAJOR_VERSION << "." << PY_MINOR_VERSION 
              << " initialized successfully!" << std::endl;
    return true;
}

void PythonInterpreter::shutdown() {
    if (m_initialized) {
        std::cout << "[PythonInterpreter] Shutting down Python..." << std::endl;
        Py_Finalize();
        m_initialized = false;
    }
}

bool PythonInterpreter::executeScript(const std::string& filePath) {
    if (!m_initialized) {
        std::cerr << "[PythonInterpreter] Python not initialized" << std::endl;
        return false;
    }
    
    FILE* file = fopen(filePath.c_str(), "r");
    if (!file) {
        std::cerr << "[PythonInterpreter] Failed to open script: " << filePath << std::endl;
        return false;
    }
    
    int result = PyRun_AnyFile(file, filePath.c_str());
    fclose(file);
    
    if (result != 0) {
        std::cerr << "[PythonInterpreter] Script execution failed: " << filePath << std::endl;
        PyErr_Print();
        return false;
    }
    
    std::cout << "[PythonInterpreter] Executed script: " << filePath << std::endl;
    return true;
}

bool PythonInterpreter::executeString(const std::string& code) {
    if (!m_initialized) {
        std::cerr << "[PythonInterpreter] Python not initialized" << std::endl;
        return false;
    }
    
    int result = PyRun_SimpleString(code.c_str());
    if (result != 0) {
        std::cerr << "[PythonInterpreter] Code execution failed" << std::endl;
        PyErr_Print();
        return false;
    }
    
    return true;
}

void* PythonInterpreter::createScriptObject(const std::string& scriptName, GameObject* gameObject) {
    if (!m_initialized) {
        return nullptr;
    }
    
    // Import the script module
    PyObject* pModule = PyImport_ImportModule(scriptName.c_str());
    if (!pModule) {
        std::cerr << "[PythonInterpreter] Failed to import module: " << scriptName << std::endl;
        PyErr_Print();
        return nullptr;
    }
    
    // Get the main class (assumed to be named after the script)
    PyObject* pClass = PyObject_GetAttrString(pModule, scriptName.c_str());
    if (!pClass || !PyCallable_Check(pClass)) {
        std::cerr << "[PythonInterpreter] Class not found in module: " << scriptName << std::endl;
        Py_DECREF(pModule);
        return nullptr;
    }
    
    // Create an instance of the class
    PyObject* pInstance = PyObject_CallObject(pClass, nullptr);
    if (!pInstance) {
        std::cerr << "[PythonInterpreter] Failed to create instance of: " << scriptName << std::endl;
        Py_DECREF(pClass);
        Py_DECREF(pModule);
        return nullptr;
    }
    
    std::cout << "[PythonInterpreter] Created script object: " << scriptName << std::endl;
    Py_DECREF(pClass);
    Py_DECREF(pModule);
    
    return pInstance; // Return Python object pointer (opaque to C++)
}

void PythonInterpreter::callMethod(void* scriptObject, const std::string& methodName, float deltaTime) {
    if (!m_initialized || !scriptObject) {
        return;
    }
    
    PyObject* pInstance = static_cast<PyObject*>(scriptObject);
    
    // Get the method
    PyObject* pMethod = PyObject_GetAttrString(pInstance, methodName.c_str());
    if (!pMethod || !PyCallable_Check(pMethod)) {
        // Method might not exist, which is OK for optional callbacks
        if (pMethod) Py_DECREF(pMethod);
        return;
    }
    
    // Call the method with deltaTime as argument
    PyObject* pArgs = PyTuple_New(1);
    PyTuple_SetItem(pArgs, 0, PyFloat_FromDouble(deltaTime));
    
    PyObject* pResult = PyObject_CallObject(pMethod, pArgs);
    if (!pResult) {
        std::cerr << "[PythonInterpreter] Error calling method: " << methodName << std::endl;
        PyErr_Print();
    }
    
    Py_XDECREF(pResult);
    Py_DECREF(pArgs);
    Py_DECREF(pMethod);
}

void PythonInterpreter::registerEngineAPI() {
    std::cout << "[PythonInterpreter] Registering engine API to Python..." << std::endl;
    
    // In production, this would use pybind11 to expose C++ classes to Python
    // For now, we'll use the C API to add basic functions
    
    executeString(R"(
print("PyroEngine API loaded!")
)");
}

} // namespace pyro
