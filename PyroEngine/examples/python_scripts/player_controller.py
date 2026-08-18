"""
PyroEngine - Standard Python Script Example

This is a standard Python script that uses the PyroEngine bindings.
Attach this script to a GameObject to control its behavior.
"""

import PyroBindings as pyro


class PlayerController:
    """
    A sample player controller script.
    This class name should match the filename (without .py extension).
    """
    
    def __init__(self):
        self.speed = 5.0
        self.jump_force = 10.0
        self.velocity = [0.0, 0.0, 0.0]
        print("[PlayerController] Initialized!")
    
    def on_start(self):
        """Called when the game object is created"""
        print("[PlayerController] Game started!")
        self.position = [0.0, 0.0, 0.0]
    
    def on_update(self, delta_time: float):
        """
        Called every frame
        
        Args:
            delta_time: Time since last frame in seconds
        """
        # Simple movement logic
        # In a real game, you would read input here
        
        # Move forward
        self.position[2] += self.speed * delta_time
        
        # Apply gravity
        self.velocity[1] -= 9.81 * delta_time
        self.position[1] += self.velocity[1] * delta_time
        
        # Ground collision (simple floor at y=0)
        if self.position[1] < 0:
            self.position[1] = 0
            self.velocity[1] = 0
        
        print(f"[PlayerController] Position: {self.position}")
    
    def on_destroy(self):
        """Called when the game object is destroyed"""
        print("[PlayerController] Goodbye!")
    
    def jump(self):
        """Make the player jump"""
        if self.position[1] <= 0.1:  # Only jump if on ground
            self.velocity[1] = self.jump_force


class CameraController:
    """
    A simple camera controller that follows the player.
    """
    
    def __init__(self):
        self.target = None
        self.offset = [0.0, 5.0, -10.0]
        print("[CameraController] Initialized!")
    
    def on_start(self):
        print("[CameraController] Camera ready!")
    
    def on_update(self, delta_time: float):
        # Smooth follow logic would go here
        pass
    
    def on_destroy(self):
        print("[CameraController] Camera disabled!")


# Example of using the engine API directly
def demo_engine_api():
    """Demonstrates using the C++ engine from Python"""
    engine = pyro.Engine.get_instance()
    
    print(f"Engine time: {engine.time}")
    print(f"Delta time: {engine.delta_time}")
    
    # Create a game object
    player = pyro.create_game_object("Player")
    player.set_position(0.0, 0.0, 0.0)
    player.set_rotation(0.0, 0.0, 0.0)
    player.set_scale(1.0, 1.0, 1.0)
    
    print(f"Created object: {player.name}")
    print(f"Position: {player.get_position()}")


if __name__ == "__main__":
    # Run the demo when executed directly
    demo_engine_api()
