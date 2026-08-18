"""
PyroEngine Easy - Simplified Python Layer

This module provides the "no-code" style interface for PyroEngine.
It wraps the standard PyroBindings to provide a more declarative,
event-driven API that's easier to use and can be converted to a
visual node editor in the future.
"""

from enum import Enum
from typing import List, Dict, Any, Tuple
import PyroBindings as pyro


class Event(Enum):
    """Available events that scripts can respond to"""
    ON_START = "on_start"
    ON_UPDATE = "on_update"
    ON_DESTROY = "on_destroy"
    ON_COLLISION = "on_collision"
    ON_TRIGGER_ENTER = "on_trigger_enter"
    ON_TRIGGER_EXIT = "on_trigger_exit"
    ON_KEY_DOWN = "on_key_down"
    ON_KEY_UP = "on_key_up"
    ON_MOUSE_CLICK = "on_mouse_click"


class Action:
    """Pre-built actions that can be used in scripts"""
    
    @staticmethod
    def move_to(target, speed: float):
        """Move towards a target position"""
        pass
    
    @staticmethod
    def rotate_to(target_angle, speed: float):
        """Rotate towards a target angle"""
        pass
    
    @staticmethod
    def wait(seconds: float):
        """Wait for a specified time"""
        pass
    
    @staticmethod
    def spawn(object_type: str, position: Tuple[float, float, float]):
        """Spawn a new object"""
        pass
    
    @staticmethod
    def destroy():
        """Destroy this object"""
        pass
    
    @staticmethod
    def play_sound(sound_name: str):
        """Play a sound effect"""
        pass
    
    @staticmethod
    def play_animation(anim_name: str):
        """Play an animation"""
        pass


class Vector3:
    """Simple 3D vector wrapper for easier access"""
    
    def __init__(self, x=0.0, y=0.0, z=0.0):
        self.x = x
        self.y = y
        self.z = z
    
    def __iter__(self):
        yield self.x
        yield self.y
        yield self.z
    
    def __getitem__(self, key):
        if key == "x" or key == 0:
            return self.x
        elif key == "y" or key == 1:
            return self.y
        elif key == "z" or key == 2:
            return self.z
        raise KeyError(f"Invalid key: {key}")
    
    def __setitem__(self, key, value):
        if key == "x" or key == 0:
            self.x = value
        elif key == "y" or key == 1:
            self.y = value
        elif key == "z" or key == 2:
            self.z = value
        raise KeyError(f"Invalid key: {key}")
    
    def distance_to(self, other) -> float:
        """Calculate distance to another vector"""
        dx = self.x - other.x
        dy = self.y - other.y
        dz = self.z - other.z
        return (dx*dx + dy*dy + dz*dz) ** 0.5


class GameObjectWrapper:
    """
    Wrapper class that provides the simplified interface for game objects.
    This is what users interact with in their scripts.
    """
    
    def __init__(self, name: str, config: Dict[str, Any] = None):
        self._name = name
        self._config = config or {}
        self._state = {}
        self._cpp_object = pyro.create_game_object(name)
        
        # Initialize properties from config
        for key, value in self._config.items():
            setattr(self, key, value)
        
        # Position, rotation, scale wrappers
        self._position = Vector3(0, 0, 0)
        self._rotation = Vector3(0, 0, 0)
        self._scale = Vector3(1, 1, 1)
    
    @property
    def position(self) -> Vector3:
        pos = self._cpp_object.get_position()
        self._position.x, self._position.y, self._position.z = pos
        return self._position
    
    @position.setter
    def position(self, value):
        if isinstance(value, Vector3):
            self._cpp_object.set_position(value.x, value.y, value.z)
        elif isinstance(value, (list, tuple)):
            self._cpp_object.set_position(value[0], value[1], value[2])
    
    @property
    def rotation(self) -> Vector3:
        return self._rotation
    
    @rotation.setter
    def rotation(self, value):
        if isinstance(value, Vector3):
            self._cpp_object.set_rotation(value.x, value.y, value.z)
        elif isinstance(value, (list, tuple)):
            self._cpp_object.set_rotation(value[0], value[1], value[2])
    
    @property
    def scale(self) -> Vector3:
        return self._scale
    
    @scale.setter
    def scale(self, value):
        if isinstance(value, Vector3):
            self._cpp_object.set_scale(value.x, value.y, value.z)
        elif isinstance(value, (list, tuple)):
            self._cpp_object.set_scale(value[0], value[1], value[2])
    
    @property
    def state(self):
        """Access internal state variables"""
        return self
    
    @property
    def name(self) -> str:
        return self._name
    
    # Helper methods for common operations
    def move_towards(self, target, speed: float):
        """Move towards a target position"""
        if isinstance(target, GameObjectWrapper):
            target = target.position
        
        direction = Vector3(
            target[0] - self.position.x,
            target[1] - self.position.y,
            target[2] - self.position.z
        )
        
        # Normalize
        length = direction.distance_to(Vector3(0, 0, 0))
        if length > 0:
            direction.x /= length
            direction.y /= length
            direction.z /= length
        
        self.position = Vector3(
            self.position.x + direction.x * speed,
            self.position.y + direction.y * speed,
            self.position.z + direction.z * speed
        )
    
    def distance_to(self, other) -> float:
        """Calculate distance to another object"""
        if isinstance(other, GameObjectWrapper):
            return self.position.distance_to(other.position)
        elif isinstance(other, Vector3):
            return self.position.distance_to(other)
        return 0.0
    
    def reached_target(self, target, threshold: float = 0.1) -> bool:
        """Check if reached a target position"""
        return self.distance_to(target) < threshold
    
    def find_object_by_tag(self, tag: str) -> 'GameObjectWrapper':
        """Find an object by tag (placeholder)"""
        # In production, this would query the engine
        return None
    
    def has_tag(self, tag: str) -> bool:
        """Check if object has a tag (placeholder)"""
        return False
    
    def take_damage(self, amount: float):
        """Take damage (placeholder)"""
        print(f"{self.name} took {amount} damage")


def GameObject(name: str):
    """
    Decorator to define a game object script.
    
    Usage:
        @GameObject("Player")
        class Player:
            CONFIG = {...}
            EVENTS = [...]
            STATE = {...}
            
            def on_start(self): ...
            def on_update(self, dt): ...
    """
    def decorator(cls):
        # Store metadata on the class
        cls._pyro_name = name
        cls._pyro_config = getattr(cls, 'CONFIG', {})
        cls._pyro_events = getattr(cls, 'EVENTS', [])
        cls._pyro_state = getattr(cls, 'STATE', {})
        
        # Wrap the class to inject helper methods
        original_init = cls.__init__
        
        def wrapped_init(self, *args, **kwargs):
            # Initialize the wrapper
            self._wrapper = GameObjectWrapper(name, cls._pyro_config)
            
            # Initialize state
            for key, value in cls._pyro_state.items():
                setattr(self, key, value)
            
            # Call original init if it exists
            if original_init is not object.__init__:
                original_init(self, *args, **kwargs)
        
        cls.__init__ = wrapped_init
        
        # Inject wrapper properties
        cls.position = property(lambda self: self._wrapper.position)
        cls.rotation = property(lambda self: self._wrapper.rotation)
        cls.scale = property(lambda self: self._wrapper.scale)
        cls.name = property(lambda self: self._wrapper.name)
        
        # Inject helper methods
        cls.move_towards = lambda self, t, s: self._wrapper.move_towards(t, s)
        cls.distance_to = lambda self, o: self._wrapper.distance_to(o)
        cls.reached_target = lambda self, t, th=0.1: self._wrapper.reached_target(t, th)
        cls.find_object_by_tag = lambda self, tag: self._wrapper.find_object_by_tag(tag)
        cls.has_tag = lambda self, tag: self._wrapper.has_tag(tag)
        cls.take_damage = lambda self, amt: self._wrapper.take_damage(amt)
        
        return cls
    
    return decorator


# Convenience functions
def log(message: str):
    """Log a message to console"""
    print(f"[PyroEasy] {message}")


def debug(value: Any):
    """Debug print a value"""
    print(f"[DEBUG] {value}")


def instantiate(prefab_name: str, position: Tuple[float, float, float] = (0, 0, 0)):
    """Instantiate a prefab at a position"""
    obj = GameObjectWrapper(prefab_name)
    obj.position = position
    return obj


def destroy(obj: GameObjectWrapper):
    """Destroy a game object"""
    # In production, this would call the engine
    pass
