# N++ Game

A programming-based game built on top of **N++** — a safe and easy to use
semi-compiled language (compiler + bytecode interpreter).

## Layout
| Folder | What's in it |
|---|---|
| `Compiler/` | N++ compiler (shared project with Noam Ron) |
| `Interpreter/` | N++ bytecode VM (shared project) |
| `Game/` | The game add-on (this project) |

## Build
```
cmake -S . -B build
cmake --build build
```
Binaries are written to `bin/`.

## Credits
The N++ compiler and interpreter are developed jointly by Nitai Vaisman and Noam Ron.
The game add-on is Nitai Vaisman's project.
