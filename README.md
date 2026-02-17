<**This is a small, cross-platform terminal physics simulation for Linux, Windows, and macOS. It features collision detection, gravity, and real-time movement.**

# Project Structure

**main.c: The primary game loop and rendering logic.**
**api/physics.h: API definitions and entity structures.**
**api/physics.c: Implementation of movement and collision logic.**
**Makefile: Build instructions for all platforms.**

# How to Build

## Linux

Run **make linux**

Run **./game**

## Windows (Cross-compile from Linux)

Run **make windows**

Run **wine game.exe or move the file to a Windows PC.**

## macOS

Run **make mac**

Run **./game**

## Controls

### W / A / S / D: Move the primary object (@).
### Space: Pause or Resume the simulation.
### R: Reset object positions to start.
### Q: Quit the program.

## Technical Details
*Rendering: Uses ANSI codes for Unix and native Console API for Windows to prevent flicker and fix Wine rendering bugs.*
*Physics: Impulse-based circle collisions and gravity logic.*
*Resolution: Best viewed in a standard 80x24 terminal window.*>