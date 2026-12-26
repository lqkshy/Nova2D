# Nova2D

A 2D game engine written in C++, with a helicopter combat game, **Helicopter Strike**, built on it.

![Gameplay](gameplay.gif)

## Download and play

Works on 64-bit Windows. You don't need to install any developer tools.

1. Open the [Releases page](https://github.com/lqkshy/Nova2D/releases).
2. Download `Nova2D-windows.zip`.
3. Right-click the zip and choose **Extract All**.
4. Open the extracted folder and double-click `Nova2D.exe`.

If Windows shows "Windows protected your PC", it is because the game is not code-signed. Click **More info**, then **Run anyway**.

## The game

Fly your helicopter and destroy every enemy to clear the level. Enemies shoot back when you get close. You have 3 lives across 3 levels, and your best score is saved.

## Controls

| Key | Action |
|---|---|
| Arrow keys / WASD | Fly |
| Space (hold) | Fire |
| P or Esc | Pause |
| Q (while paused) | Quit to menu |
| F1 | Debug tools |
| F11 | Fullscreen |

## Engine features

- Entity Component System (ECS)
- Event bus for collisions
- Levels written in Lua
- Sprite animation, camera follow and collision detection
- Health bars and text rendering
- Sound effects with SDL3_mixer
- Debug view with collision boxes and an ImGui panel

## Build from source

You need Windows, [Git](https://git-scm.com/), [CMake](https://cmake.org/) 3.24 or newer (use the latest), and Visual Studio with **Desktop development with C++**.

```
git clone https://github.com/lqkshy/Nova2D.git
cd Nova2D
.\build.bat
```

The first build needs internet, because it downloads SDL automatically.

## Project structure

```
Nova2D/
  src/       engine and game code
  assets/    images, fonts, sounds, tilemaps and Lua levels
  libs/      ImGui, GLM, Lua and sol2
```

## Built with

C++20, SDL3, SDL3_image, SDL3_ttf, SDL3_mixer, Dear ImGui, GLM, Lua 5.4 and sol2

## Credits

Built while following Pikuma's "C++ 2D Game Engine Programming" course by Gustavo Pezzi, using SDL3.
