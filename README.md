# Snake Game (SDL3)

A simple snake game written in C using SDL3, with sound effects and basic graphics.

## Features

* Classic snake gameplay
* Sound effects
* Text rendering using SDL3_ttf
* Image loading using SDL3_image

---

## Build Environment (Windows)

This project is currently configured to build on Windows using:

* OS: Windows 11
* Toolchain: MSYS2 (UCRT64)
* Compiler: GCC (UCRT64)
* Libraries:

  * SDL3
  * SDL3_image
  * SDL3_ttf

---

## Setup Instructions (MSYS2 UCRT64)

1. Install MSYS2 from https://www.msys2.org/

2. Open the **MSYS2 UCRT64** shell

3. Install dependencies:

```
pacman -S mingw-w64-ucrt-x86_64-gcc \
          mingw-w64-ucrt-x86_64-SDL3 \
          mingw-w64-ucrt-x86_64-SDL3-image \
          mingw-w64-ucrt-x86_64-SDL3-ttf \
          make
```

4. Build the project:

```
make
```

5. Run the game:

```
./snake.exe
```

---

## Notes on Portability

The source code is designed to be portable thanks to SDL3. However, the current Makefile is configured specifically for the MSYS2 UCRT64 environment on Windows.

If you're using Linux or macOS, you should be able to compile the project with minor adjustments to the build process.

Sorry about the lack of support for other operating systems. I don't really know a lot about build systems or tooling.

---

## Dependencies

* SDL3
* SDL3_image
* SDL3_ttf

---

## License

MIT

---

## Screenshots

<img width="638" height="498" alt="Snake In C Screenshot" src="https://github.com/user-attachments/assets/0204cc5e-e720-4ba9-ba2d-87614a51a85b" />


