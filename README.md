# 2D-Shooter

2D platformer/shooter game built in C++ using the `sgg` graphics library.  
University project — Object-Oriented Programming / Game Development

---

## Gameplay

- Move with **A / D**, sprint with **LSHIFT**
- Jump with **W**
- Shoot with **SPACE** (direction follows movement)
- Collect **ammo** and **life** pickups
- Defeat all enemies to clear the level

---

## Build Instructions

### Requirements
- Visual Studio 2019 / 2022
- `sgg` graphics library (included in project dependencies)

### Steps
1. Open the `.sln` file in Visual Studio
2. Set configuration to **Debug x64** or **Release x64**
3. Build → Run (`F5`)

> Assets must be located in the `assets\` folder relative to the executable.

---

## Project Structure

```
uncharted-game/
│
├── main.cpp              # Entry point
├── gamestate.cpp/h       # Singleton game state manager
├── level.cpp/h           # Level logic, blocks, enemy & bullet management
├── player.cpp/h          # Player movement, animation, shooting, collision
├── enemies.cpp/h         # Enemy AI (follows player on X axis)
├── bullet.cpp/h          # Bullet physics & lifetime
├── pickup.cpp/h          # Ammo & life pickups
├── gameobject.cpp/h      # Base class for all game objects
├── box.h                 # AABB collision detection
├── util.h                # Helper macros
├── scancodes.h           # Keyboard scancode definitions
│
└── assets/               # Textures, sounds (not tracked in git)
```

---

## Architecture

The game uses a **Singleton GameState** that manages the current level, player, and pickups. All game entities inherit from `GameObject`. Collision detection is handled via **AABB** (Axis-Aligned Bounding Boxes) defined in `box.h`.

---

## Author

Georgios Tountas | AM: 3200197  
Object-Oriented Programming — 2025/2026
