# CLAUDE.md — N++ Game

## What this repo is
Nitai's personal school project: a programming-based game built as an add-on to
**N++**, the semi-compiled language (Compiler + bytecode Interpreter/VM) that Nitai
and Noam are building together.

- `Compiler/`, `Interpreter/` — the shared N++ compiler/VM (C++, CMake). Upstream lives
  on GitLab: https://gitlab.com/NoamRon1/Hadera-704-NPP (the original PoC came from
  https://github.com/NoamRon1/npp at commit 2bd075e).
- `Game/` — the game add-on. Everything Nitai asks for that is game-specific goes here.

## Hard rules
1. **GitLab is read-only. Never push, commit, open MRs, comment, or modify anything on
   gitlab.com/NoamRon1/Hadera-704-NPP.** It may only be pulled from.
2. **The only push target is GitHub `nitaivaisman/npp-game`.**
3. Commits are authored as `nitaivaisman <nitaivais@gmail.com>`.
4. Don't modify the shared compiler code in `Compiler/` / `Interpreter/` for game needs
   unless Nitai asks; prefer extending from `Game/`. When syncing from GitLab, the
   shared folders are overwritten with upstream — keep game changes out of them.

## Syncing from GitLab
1. gitlab.com is blocked from the Claude workspace: Nitai attaches a zip of the whole repo for each sync.
2. Replace `Compiler/`, `Interpreter/` and top-level shared files with upstream's.
3. Leave `Game/`, `CLAUDE.md`, `README.md` and `.gitignore` intact; upstream README goes to `NPP_README.md`. Skip build dirs (`build/`, `bin/`, `cmake-build-*`).
4. Commit as `sync: compiler from GitLab (<date>)` and push to GitHub.

## Linked tools
- Trello: "N++ Game" board — https://trello.com/b/W4wxMyJZ/n-game
  (lists: Backlog, To Do, In Progress, Done)
- Google Drive: "N++ Game" folder — https://drive.google.com/drive/folders/1gOql5OGb8Vpon3oQSlnMNksgdMYASalO
- Google Classroom: not connected.

## Build
```
cmake -S . -B build && cmake --build build   # binaries land in bin/
```
