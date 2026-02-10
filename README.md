# Analog Clock (raylib + C)

A simple analog clock made in **C** using **raylib**.  
It displays the current system time with hour, minute, and second hands.

## Features

- Real-time clock (updates every frame)
- Hour hand moves smoothly based on minutes
- Minute hand moves smoothly based on seconds
- Second hand updates every second
- Clock tick markers (60 marks, with bigger marks every 5 minutes)
- Anti-aliasing enabled (`FLAG_MSAA_4X_HINT`)

## Requirements

- C compiler (clang recommended)
- raylib (Windows static library in this project)
- Windows libraries:
  - opengl32
  - gdi32
  - winmm
  - user32
  - shell32
