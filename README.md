# N++ Game

A programming-based game built on top of **N++** — a safe and easy to use
semi-compiled language (compiler + bytecode interpreter).

## Layout
| Folder | What's in it |
|---|---|
| `Compiler/` | N++ compiler (shared project with Noam Ron) — see [NPP_README.md](NPP_README.md) |
| `Interpreter/` | N++ bytecode VM (shared project) |
| `Disassembler/` | Bytecode disassembler (shared project) |
| `Game/` | The game add-on (this project) |
| `docs/` | [N++ design document](docs/NPP_Project_Design.md) and [game description](docs/Game_Description.md) |

## Build
```
cmake -S . -B build
cmake --build build
```
Binaries are written to `bin/`.

## Credits
The N++ compiler and interpreter are developed jointly by Nitai Vaisman and Noam Ron.
The game add-on is Nitai Vaisman's project.
