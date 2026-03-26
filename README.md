# 🌌 Black Hole Simulation (C + SDL2)

A simple gravitational simulation written in **C using SDL2**.

Stars orbit a black hole and are eventually pulled into it by gravitational force.

## ✨ Features

- 2D gravitational simulation
- Randomly generated stars
- Real-time rendering
- Stars respawn after falling into the black hole

## 🧠 Physics

The simulation uses a simplified gravitational formula:

F = (G * M) / d²

Where:

- **G** = simulated gravitational constant
- **M** = mass of the black hole
- **d** = distance from the star

## 📦 Requirements

- GCC
- SDL2

## ⚙️ Compile (MSYS2 / Linux)

```bash
gcc blackhole.c -o blackhole -lmingw32 -lSDL2main -lSDL2 -lm
```

Run:

```bash
./blackhole
```

## 🖥️ Example

The program opens a window where stars orbit a central black hole.

## 👨‍💻 Author

Created by **Rafael Monteiro**