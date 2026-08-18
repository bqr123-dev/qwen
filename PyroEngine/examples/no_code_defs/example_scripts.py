"""
PyroEngine - Simplified No-Code Style Script

This is the "simplified Python" layer that provides a blueprint-like,
event-driven interface. Users can create game logic without writing
traditional Python code - more like filling out a form or connecting nodes.

The syntax is designed to be:
1. Declarative (what should happen, not how)
2. Event-driven (respond to events)
3. Visual-friendly (can be converted to a node editor later)
"""

from pyro_easy import GameObject, Event, Action


# ============================================================
# EXAMPLE 1: Simple Moving Platform
# ============================================================

@GameObject("MovingPlatform")
class MovingPlatform:
    """A platform that moves back and forth"""
    
    # Configuration (like inspector properties in Unity)
    CONFIG = {
        "speed": 2.0,
        "distance": 5.0,
        "axis": "x"  # x, y, or z
    }
    
    # Events to respond to
    EVENTS = [
        Event.ON_START,
        Event.ON_UPDATE,
    ]
    
    def on_start(self):
        """Initialize the platform"""
        self.start_position = self.position
        self.direction = 1
    
    def on_update(self, dt):
        """Move the platform"""
        # Simple declarative movement
        move_amount = self.speed * dt * self.direction
        
        if self.axis == "x":
            self.position.x += move_amount
        elif self.axis == "y":
            self.position.y += move_amount
        else:
            self.position.z += move_amount
        
        # Check if we need to reverse direction
        distance_moved = abs(self.position[self.axis] - self.start_position[self.axis])
        if distance_moved >= self.distance:
            self.direction *= -1


# ============================================================
# EXAMPLE 2: Enemy AI with State Machine
# ============================================================

@GameObject("Enemy")
class Enemy:
    """Simple enemy that patrols and chases player"""
    
    CONFIG = {
        "patrol_speed": 1.5,
        "chase_speed": 4.0,
        "detection_range": 10.0,
        "patrol_points": [(0, 0, 0), (10, 0, 0), (10, 0, 10), (0, 0, 10)]
    }
    
    EVENTS = [
        Event.ON_START,
        Event.ON_UPDATE,
        Event.ON_COLLISION,
    ]
    
    STATE = {
        "current_state": "PATROL",
        "current_point_index": 0,
    }
    
    def on_start(self):
        self.state.current_state = "PATROL"
        self.state.current_point_index = 0
    
    def on_update(self, dt):
        # State machine using simple if/else (could be visual nodes)
        if self.state.current_state == "PATROL":
            self._patrol(dt)
        elif self.state.current_state == "CHASE":
            self._chase(dt)
        
        # Check for player detection
        player = self.find_object_by_tag("player")
        if player:
            distance = self.distance_to(player)
            if distance < self.detection_range:
                self.state.current_state = "CHASE"
            else:
                self.state.current_state = "PATROL"
    
    def _patrol(self, dt):
        """Patrol between points"""
        target = self.patrol_points[self.state.current_point_index]
        self.move_towards(target, self.patrol_speed * dt)
        
        if self.reached_target(target):
            self.state.current_point_index = (self.state.current_point_index + 1) % len(self.patrol_points)
    
    def _chase(self, dt):
        """Chase the player"""
        player = self.find_object_by_tag("player")
        if player:
            self.move_towards(player.position, self.chase_speed * dt)
    
    def on_collision(self, other):
        """Handle collision"""
        if other.has_tag("player"):
            # Deal damage to player
            other.take_damage(10)


# ============================================================
# EXAMPLE 3: Interactive Door
# ============================================================

@GameObject("Door")
class Door:
    """A door that opens when player approaches"""
    
    CONFIG = {
        "open_angle": 90.0,
        "open_speed": 45.0,  # degrees per second
        "auto_close": True,
        "close_delay": 3.0,
    }
    
    EVENTS = [
        Event.ON_START,
        Event.ON_UPDATE,
        Event.ON_TRIGGER_ENTER,
        Event.ON_TRIGGER_EXIT,
    ]
    
    STATE = {
        "is_open": False,
        "is_opening": False,
        "is_closing": False,
        "close_timer": 0.0,
    }
    
    def on_start(self):
        self.initial_rotation = self.rotation
    
    def on_trigger_enter(self, other):
        if other.has_tag("player"):
            self.open()
    
    def on_trigger_exit(self, other):
        if other.has_tag("player") and self.auto_close:
            self.schedule_close()
    
    def on_update(self, dt):
        if self.state.is_opening:
            self._open_door(dt)
        elif self.state.is_closing:
            self._close_door(dt)
        
        if self.state.is_open and self.auto_close:
            self.state.close_timer -= dt
            if self.state.close_timer <= 0:
                self.close()
    
    def open(self):
        self.state.is_opening = True
        self.state.is_closing = False
    
    def close(self):
        self.state.is_closing = True
        self.state.is_opening = False
    
    def schedule_close(self):
        self.state.close_timer = self.close_delay
    
    def _open_door(self, dt):
        angle = self.rotation.y + self.open_speed * dt
        if angle >= self.initial_rotation.y + self.open_angle:
            angle = self.initial_rotation.y + self.open_angle
            self.state.is_opening = False
            self.state.is_open = True
        self.rotation.y = angle
    
    def _close_door(self, dt):
        angle = self.rotation.y - self.open_speed * dt
        if angle <= self.initial_rotation.y:
            angle = self.initial_rotation.y
            self.state.is_closing = False
            self.state.is_open = False
        self.rotation.y = angle


# ============================================================
# How to use this system:
# 
# 1. Decorate your class with @GameObject("Name")
# 2. Define CONFIG for customizable properties
# 3. List EVENTS you want to handle
# 4. Define STATE for internal variables
# 5. Implement event methods (on_start, on_update, etc.)
#
# This can be extended to a visual node editor where:
# - CONFIG becomes input fields
# - EVENTS become trigger nodes
# - STATE becomes variable nodes
# - Methods become action nodes
# ============================================================
