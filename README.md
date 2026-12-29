<h1 align="center">🕯️ Alone in the Dark: First Person</h1>

<p align="center">
  An independent first-person reimagining of the original Alone in the Dark experience.
</p>

<p align="center">
  Built upon the <a href="https://github.com/yaz0r/FITD">FITD project</a>, this independent project introduces its own modifications, experiments and gameplay direction.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Status-Early%20Development-yellow" alt="Status: Early Development">
  <img src="https://img.shields.io/badge/Platform-Windows-blue" alt="Platform: Windows">
  <img src="https://img.shields.io/badge/Language-C%2B%2B-orange" alt="Language: C++">
  <img src="https://img.shields.io/badge/Based%20on-FITD-8A2BE2" alt="Based on FITD">
  <img src="https://img.shields.io/badge/License-GPL--2.0-lightgrey" alt="License: GPL-2.0">
</p>

<p align="center">
  <img width="400" src="https://github.com/user-attachments/assets/eeef4e48-5298-4e2e-991e-c516aa81b321" />
  <img width="400" src="https://github.com/user-attachments/assets/6c92d8bf-f584-4d34-b2ce-0e5f684576c6" />
</p>

---

## 📖 About

This project explores a different perspective on the classic Alone in the Dark universe, transforming its gameplay experience into a first-person adventure.

The goal is to explore the original environments and atmosphere through a first-person perspective while preserving the essence of the classic survival horror experience.

---

## 📸 Screenshots

### First-Person View

<p align="center">
  <img src="docs/images/first-person-attic.png" alt="The Attic seen in first person, with a weapon in hand" width="800">
  <br>
  <em>The Attic in first person (work in progress)</em>
</p>

### Classic View, for Reference

| The Attic | Aiming the rifle |
|:---:|:---:|
| <img src="docs/images/classic-view-attic.png" alt="Fixed-camera view of the Attic" width="400"> | <img src="docs/images/classic-view-aiming.png" alt="Edward Carnby aiming a rifle" width="400"> |

### Characters

| Edward Carnby | Emily Hartwood |
|:---:|:---:|
| <img src="docs/images/edward-carnby.png" alt="Edward Carnby" height="360"> | <img src="docs/images/emily-hartwood.png" alt="Emily Hartwood" height="360"> |

---

## 🚧 Development Status

**Early Development**

The character's first-person actions, sound, CD music and the in-game menu are in place. Development is now focused on the environments, starting with the Attic.

> **Note:** This is an ongoing experimental project. Features, mechanics and environments are subject to change.

---

## ✨ What Has Been Done

### First-Person Gameplay

- First-person camera with mouse look, and visible arms and legs for both Edward Carnby and Emily Hartwood
- Running, searching/opening and pushing, each with its own hand poses
- Fighting based on the original animations: punches and kick, with different moves for each character
- Held items shown in the character's hands
- Red crosshair while aiming the rifle or the revolver *(new, not in the original game)*
- Muzzle flash and smoke when a shot is fired *(new, not in the original game)*

### Fixes and Additions to the FITD Base

- Sound effects play at the correct speed and pitch on 48 kHz audio devices
- Looping and chained sound effects
- CD music, read from the original disc in the drive or from a `.cue`/`.bin` image
- In-game menu (ESC): the picture frame shows the paused game, and the music, sound effects and quit options work

---

## 🎮 Controls

| Key | Action |
|:---|:---|
| F1 | Toggle first-person view |
| F2 | Turn the camera 180° |
| F4 | Release / capture the mouse |
| Mouse | Look around and turn |
| Space or left mouse button | Action (fight, search, push) |
| W A S D or arrow keys | Move |
| Space with a firearm in hand | Aim |
| Left mouse button (or W / up arrow) while aiming | Fire |
| ESC | In-game menu |

---

## 💿 Game Files and Music

> **Note:** The original game files are required and are **not** included in this repository.

Sound effects come from the installed game (`LISTSAMP.PAK`). The music is on the audio tracks of the original CD, and the game looks for it in:

- the original CD in the computer's drive, or
- a `.cue` + `.bin` image of the CD, in the same folder as the `.PAK` files, or
- extracted tracks named `Track02.wav`, `Track03.wav` and so on, in that folder or in a `MUSIC` folder inside it

---

## 🗺️ Development Roadmap

The roadmap is organized by game areas and core systems, following the original game's resource structure.

### 🏚️ Game Areas

| Area | Original Resources | Status |
|:---|:---|:---:|
| The Attic (Loft) | CAMERA00.PAK | 🟢 In Progress |
| Second Floor | CAMERA01.PAK | ⚪ Planned |
| First Floor | CAMERA02.PAK | ⚪ Planned |
| Ground Floor | CAMERA03.PAK | ⚪ Planned |
| Cellar | CAMERA04.PAK | ⚪ Planned |
| Underground Areas | CAMERA05.PAK | ⚪ Planned |
| Pregzt's Tomb | CAMERA06.PAK | ⚪ Planned |
| Exterior & Surroundings | CAMERA07.PAK | ⚪ Planned |

### ⚙️ Core Systems

| System | Original Resources | Status |
|:---|:---|:---:|
| First-Person Camera & Controls | CAMERA00–07 | 🟡 In Development |
| Character Actions (run, fight, push, search) | LISTANIM / LISTANI2 | 🔵 Completed |
| Firearms (crosshair, muzzle flash) | LISTLIFE / LISTBODY | 🟡 In Development |
| 3D Models & Held Items | LISTBODY / LISTBOD2 | 🟡 In Development |
| Character & Object Animations | LISTANIM / LISTANI2 | ⚪ Planned |
| Interactive Objects | LISTLIFE | ⚪ Planned |
| Audio & Sound Effects | LISTSAMP | 🔵 Completed |
| Music System | CD audio tracks | 🔵 Completed |
| In-Game Menu (ESC) | ITD_RESS / Language PAKs | 🔵 Completed |
| Save / Load List | – | ⚪ Planned |
| Room & Environment Data | ETAGE00–07 | ⚪ Planned |
| Text & Localization | Language PAKs | ⚪ Planned |
| Visual Resources & UI | ITD_RESS | ⚪ Planned |

**Status Legend**

- 🟢 In Progress
- 🟡 In Development
- ⚪ Planned
- 🔵 Completed

*The roadmap represents development intentions and may change as the project evolves.*

---

## 🤝 Original Project & Credits

This project is based on [FITD](https://github.com/yaz0r/FITD), originally developed by **yaz0r**.

The audio work also relied on [Alone in the Dark Classic Reborn](https://github.com/nayo186/AloneInTheDarkClassicReborn), another FITD-based project, by **nayo186**. It was the reference for the 48 kHz audio fix, the looping sound rules and the CD track handling.

Both projects are licensed under the GNU General Public License v2.0 (GPL-2.0). This project is a modified version of FITD, changed since December 2026, and is distributed under the same license.

All original copyright notices and applicable license terms are preserved.

---

## 📄 License

GNU General Public License v2.0 (GPL-2.0).

See [LICENSE](LICENSE) for details.

---

## ⚠️ Disclaimer

Alone in the Dark is the intellectual property of its respective rights holders. This is an independent, unofficial fan project and is not affiliated with or endorsed by the original rights holders.

---

## 🛠️ Technologies

* C++
* CMake
* Visual Studio 2022
* FITD engine
* SDL
* bgfx
* Dear ImGui
* SoLoud
* zlib
* Original game resources (`.PAK`)

---

<p align="center">
  Exploring a survival horror classic through a new pair of eyes. 🕯️
</p>
