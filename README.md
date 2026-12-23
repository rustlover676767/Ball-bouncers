# Sand Particle Simulation

A fun terminal rice with interactive sand particles that respond to your mouse cursor!

## Features

- **Interactive physics**: Your mouse acts as a "wind source" that scatters sand grains
- **Smooth animation**: 60 FPS with proper physics (gravity, friction, collision)
- **Visual feedback**: See the influence radius around your cursor
- **Reset function**: Press 'R' to reset the sand

## Controls

- **Click & Drag**: Scatter the sand particles
- **R**: Reset sand position
- **SHIFT**: Increase interaction radius
- **CTRL**: Decrease interaction radius

## How to Build & Run

```bash
# Install dependencies (Gentoo)
sudo emerge media-libs/raylib

# Compile
gcc -o rice rice.c -lraylib -lm -ldl -lpthread

# Run
./rice
```

Or use the Makefile:

```bash
make
make run
```

## Requirements

- Raylib library installed
- A display with a window manager (runs in a window)

Enjoy your sand rice! 🏜️
