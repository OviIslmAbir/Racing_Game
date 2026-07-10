# 🏎️ Neon Drift Racer

A futuristic ASCII console racing game built in C++ for Windows. Dodge incoming obstacles, survive as speed increases, and chase the high score — all rendered with flicker-free, colorized console graphics.

## 🎮 Features

- **Move Car** — Switch between 3 lanes using arrow keys
- **Obstacles** — Randomly spawning barriers you must dodge
- **Speed Increase** — Game gets progressively faster as your score climbs
- **Score** — Earn points for every obstacle you dodge
- **Pause** — Pause and resume anytime mid-race
- **High Score** — The best score is saved to disk and persists between sessions

## 🕹️ Controls

| Key | Action |
|-----|--------|
| ← / → | Change lane |
| P | Pause / Resume |
| ESC | Quit |
| R | Retry (on Game Over screen) |
| Enter | Start game (on title screen) |

## 🛠️ Tech Stack

- **Language:** C++
- **Libraries:** `windows.h`, `conio.h` (Windows console API)
- **Platform:** Windows only (uses native console cursor/color functions)

## ⚙️ Build & Run

### Using g++ / MinGW
```bash
g++ racing_game.cpp -o racing_game.exe
racing_game.exe
```

### Using Code::Blocks
1. Open `racing_game.cpp` in a new project
2. Build (F9) and Run

> **Note:** This game relies on `windows.h` and `conio.h`, so it only compiles and runs on Windows.

## 📁 Project Structure

```
├── racing_game.cpp     # Main game source code
├── highscore.txt        # Auto-generated file storing the high score
└── README.md
```

## 📸 Preview

```
+============================+
|      /###\                 |
|      \###/                 |
|                             |
|            /###\           |
|            \###/           |
|                             |
|      A                     |
|   <___>                    |
+============================+
```

## 👤 Author

Built by **Ovi Islam Abir**
