# PyroEngine - C++ Core with Python Scripting

A 3D game engine with a **C++ kernel** and **Python logic layer**, featuring both standard Python scripting and a simplified "no-code" style interface.

## Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    Game Logic Layer                          │
│  ┌─────────────────┐         ┌─────────────────────────┐    │
│  │ Standard Python │         │ Simplified Python (DSL) │    │
│  │   Scripts       │         │   pyro_easy             │    │
│  └────────┬────────┘         └───────────┬─────────────┘    │
│           │                              │                   │
│           └──────────────┬───────────────┘                   │
│                          │                                    │
│              ┌───────────▼────────────┐                      │
│              │   pybind11 Bindings    │                      │
│              └───────────┬────────────┘                      │
├──────────────────────────┼───────────────────────────────────┤
│                    C++ Engine Core                           │
│  ┌────────────┐  ┌────────────┐  ┌────────────┐             │
│  │  Renderer  │  │  Physics   │  │  Scripting │             │
│  │ (OpenGL)   │  │  (Bullet)  │  │  (Python)  │             │
│  └────────────┘  └────────────┘  └────────────┘             │
│                                                              │
│  ┌────────────┐  ┌────────────┐                             │
│  │   Scene    │  │   GameObject/Component  │                │
│  │  Manager   │  │      (ECS)             │                 │
│  └────────────┘  └────────────┘                             │
└─────────────────────────────────────────────────────────────┘
```

## Features

- **C++ Performance Core**: High-performance rendering and physics in C++
- **Python Flexibility**: Write game logic in Python
- **Two Scripting Modes**:
  1. **Standard Python**: Full control with `PyroBindings`
  2. **Simplified Python**: Declarative, event-driven API (`pyro_easy`)
- **ECS Architecture**: Entity-Component-System pattern
- **OpenGL Rendering**: Modern OpenGL 4.5 backend
- **Physics Integration**: Bullet Physics ready
- **Hot-Reloadable Scripts**: Modify Python scripts without recompiling C++

## Project Structure

```
PyroEngine/
├── CMakeLists.txt              # Build configuration
├── include/pyro/               # C++ headers
│   ├── Engine.h
│   ├── GameObject.h
│   ├── Renderer.h
│   ├── PhysicsWorld.h
│   └── PythonInterpreter.h
├── src/                        # C++ source files
│   ├── core/
│   ├── renderer/
│   ├── physics/
│   └── scripting/
├── bindings/                   # pybind11 bindings
│   └── pyro_bindings.cpp
├── examples/
│   ├── python_scripts/         # Standard Python scripts
│   │   └── player_controller.py
│   └── no_code_defs/          # Simplified Python DSL
│       ├── pyro_easy.py
│       └── example_scripts.py
└── assets/                     # Game assets
```

## Building

### Prerequisites

- **CMake** 3.20+
- **Python** 3.12+
- **pybind11**
- **OpenGL** development libraries
- **GLFW** and **GLEW**
- (Optional) **Bullet Physics**

### Build Steps

```bash
# Create build directory
mkdir build && cd build

# Configure with CMake
cmake .. -DPYTHON_EXECUTABLE=$(which python3.12)

# Build
cmake --build . --config Release

# Install (optional)
cmake --install .
```

## Usage

### Method 1: Standard Python Scripting

```python
# examples/python_scripts/player_controller.py
import PyroBindings as pyro

class PlayerController:
    def __init__(self):
        self.speed = 5.0
    
    def on_start(self):
        print("Game started!")
    
    def on_update(self, delta_time: float):
        # Move player
        self.position.z += self.speed * delta_time
```

### Method 2: Simplified "No-Code" Style

```python
# examples/no_code_defs/example_scripts.py
from pyro_easy import GameObject, Event, Action

@GameObject("MovingPlatform")
class MovingPlatform:
    CONFIG = {
        "speed": 2.0,
        "distance": 5.0,
        "axis": "x"
    }
    
    EVENTS = [Event.ON_START, Event.ON_UPDATE]
    
    def on_start(self):
        self.start_position = self.position
        self.direction = 1
    
    def on_update(self, dt):
        move_amount = self.speed * dt * self.direction
        if self.axis == "x":
            self.position.x += move_amount
        
        # Auto-reverse at distance limit
        if abs(self.position.x - self.start_position.x) >= self.distance:
            self.direction *= -1
```

### C++ Main Application

```cpp
#include "pyro/Engine.h"

int main() {
    auto& engine = pyro::Engine::getInstance();
    
    engine.initialize(1280, 720, "My Game");
    engine.executePythonScript("scripts/player_controller.py");
    engine.run();
    
    return 0;
}
```

## Simplified Python DSL Features

The `pyro_easy` module provides:

1. **Declarative Configuration**: Define properties in `CONFIG` dict
2. **Event-Driven**: List events in `EVENTS` array
3. **State Management**: Internal state in `STATE` dict
4. **Helper Methods**: Built-in functions like `move_towards()`, `distance_to()`
5. **Visual-Friendly**: Can be converted to node-based editor later

## Roadmap

- [ ] Complete GLFW window management
- [ ] Integrate Bullet Physics
- [ ] Add asset loading system
- [ ] Create visual node editor for DSL
- [ ] Add Vulkan backend
- [ ] Implement hot-reload for Python scripts
- [ ] Add audio system
- [ ] Create scene editor GUI

## License

MIT License - See LICENSE file for details

## Contributing

This is a learning/prototype project. Contributions welcome!
