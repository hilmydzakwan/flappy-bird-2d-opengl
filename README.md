<div align="center">

# 🐦 Flappy Bird 2D — OpenGL & FreeGLUT

Reimplementation of the **Flappy Bird** game in 2D graphics using **C++**, **OpenGL**, and **FreeGLUT**.
Built as a project for the **Computer Graphics** course.

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue?style=flat-square)
![Graphics](https://img.shields.io/badge/Graphics-OpenGL-5586A4?style=flat-square)
![Library](https://img.shields.io/badge/Library-FreeGLUT-orange?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=flat-square)
![License](https://img.shields.io/badge/License-MIT-green?style=flat-square)

</div>

---

## Preview

<div align="center">

https://github.com/user-attachments/assets/58e22169-5096-4c61-bbb6-e7c93da661bb

| Start Screen | Gameplay | Game Over |
|:---:|:---:|:---:|
| ![Start](assets/screenshots/start.png) | ![Gameplay](assets/screenshots/gameplay.png) | ![Game Over](assets/screenshots/gameover.png) |

</div>

## Features
- Simple physics: **gravity** & **jump** for the bird
- Dynamic bird rotation following velocity direction ("diving" & "flying" effects)
- Pipes with random gaps that **shrink as the score increases** (rising difficulty)
- Progressively increasing pipe speed → the game gets more challenging
- Background music & sound effect on scoring (via Windows Multimedia API)
- Decorative visual elements (clouds) drawn procedurally with `GL_TRIANGLE_FAN`
- Real-time score & high score system
- Quick restart with a single button

---

## Controls
| Key | Action |
|:---:|---|
| `SPACE` | Start game / make the bird fly (jump) |
| `R` | Restart game |

---

## Tech Stack
- **Language:** C++
- **Graphics:** OpenGL (Fixed-Function Pipeline / Immediate Mode)
- **Windowing & Input:** FreeGLUT
- **Audio:** Windows Multimedia API (`winmm.lib`, `mciSendString`, `PlaySound`)
- **Platform:** Windows

---

## Project Structure
```
flappy-bird-2d-opengl/
├── .vscode/
│   └── tasks.json          # VS Code build task configuration
├── assets/
│   ├── musik.wav           # Background music
│   ├── sound.wav           # Score sound effect
│   └── screenshots/        # Screenshots & GIFs for the README
├── src/
│   └── main.cpp            # Main game source code
├── .gitignore
├── LICENSE
└── README.md
```

---

## Installation & Running

### Prerequisites
- **Windows OS** (uses the Windows Multimedia API for audio)
- C++ compiler (**MinGW-w64** / g++ recommended)
- **FreeGLUT** (headers & library) installed and linked in your compiler
- **VS Code** (optional, `.vscode/tasks.json` config already included)

### Build via terminal (g++ / MinGW)
```bash
g++ src/main.cpp -o flappybird.exe -lfreeglut -lopengl32 -lglu32 -lwinmm
```

### Run
```bash
./flappybird.exe
```

### Build via VS Code
1. Open the project folder in VS Code
2. Make sure the Microsoft **C/C++** extension is installed
3. Press `Ctrl+Shift+B` to run the build task from `.vscode/tasks.json`
4. Run the generated `.exe` file

---

## About the Project
This project was built to fulfill an assignment for the **Computer Graphics** course, focusing on applying concepts such as:
- 2D transformations (object translation & rotation using `glTranslatef`, `glRotatef`)
- Graphics primitives (`GL_TRIANGLE_FAN`, `GL_POLYGON`, `GL_TRIANGLES`)
- Time-based animation (`glutTimerFunc`) and double buffering
- Simple bounding-area-based collision detection
- On-screen text rendering (`glutBitmapCharacter`)

---

## Roadmap / Future Development
- [ ] Re-enable the collision detection system
- [ ] Add particle effects on game over
- [ ] Persistent leaderboard/high score (file-based)
- [ ] Cross-platform build (Linux/macOS) with an alternative audio library

---

## License
This project is licensed under the [MIT License](LICENSE) — free to use, modify, and distribute with attribution.

---

<div align="center">

Developed by Muhammad Hilmy Al-dzakwan

GitHub: https://github.com/hilmydzakwan

</div>
