# CURSE OF THE DARK — Build 0.1

A first-person 3D horror prototype set in a fictional Egyptian village.
This is the first playable foundation, not the complete game.

## Features in this build

- C++20 project structure
- raylib 5.5 fetched automatically by CMake
- First-person mouse look
- WASD movement and Shift sprint
- Flashlight toggle (F) with a temporary visual beam marker
- Low-poly village, houses, torches, and tomb entrance
- Interaction prompt and tomb interaction (E)
- Basic HUD and frame-rate cap

## Requirements

- Windows 10/11
- Visual Studio 2022 with **Desktop development with C++**
- CMake 3.20 or newer
- Internet connection for the first configure/build (CMake downloads raylib)

## Build on Windows

Open **Developer PowerShell for VS 2022**, then run:

```powershell
cd path\to\curse_of_the_dark
cmake -S . -B build
cmake --build build --config Release
```

Run:

```powershell
.\build\Release\curse_of_the_dark.exe
```

If your generator puts the executable elsewhere, look inside the `build` directory.

## Controls

| Key | Action |
|---|---|
| W A S D | Move |
| Mouse | Look |
| Left Shift | Sprint |
| F | Toggle flashlight |
| E | Interact with tomb when close |
| Esc | Release / recapture mouse |
| Esc or window close | Exit |

## Current limitations

- The flashlight is currently a visual prototype marker, not a real lighting/shadow system.
- World geometry is placeholder low-poly art.
- Player movement has world bounds but not per-wall collision yet.
- No monsters, weapons, save system, voice acting, or Arabic localization yet.
- The tomb interaction currently changes the prototype state; it does not load an underground level.

## Planned next build

Build 0.2: proper collision, improved village layout, flashlight shader, footsteps, and a first interior room.

## Create a Windows EXE automatically

**Option A — GitHub Actions (no C++ setup on your PC):**
1. Create a new, empty repository on GitHub.
2. Upload the contents of this project folder to that repository.
3. Open the repository's **Actions** tab.
4. Select **Build CURSE OF THE DARK for Windows**.
5. Click **Run workflow** and wait for it to finish.
6. Open the completed run and download the artifact named
   `CURSE_OF_THE_DARK-Windows-x64`.
7. Extract the ZIP and run `curse_of_the_dark.exe`.

The workflow compiles the project on a Windows build machine. It does not
mean the game has been tested on every Windows PC.

**Option B — Build on your own Windows PC:**
Install Visual Studio 2022 (Desktop development with C++) and CMake 3.20+.
Open PowerShell in this folder and run:

```powershell
powershell -ExecutionPolicy Bypass -File .\build_windows.ps1
```

The EXE will be placed in the `dist` folder.
