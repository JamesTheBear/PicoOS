# PicoOS

PicoOS is a lightweight operating system designed for the Pico 2. It brings an 80s spin to modern hardware and embraces the limitations of the time. It comes with a built-in Lua interpreter and a text editor so you can write and run scripts on the system itself. It currently only runs a text based interface but I'm hoping to add a GUI later (albeit a simple one).

This is a personal learning project and my first public repository so I hope people enjoy.

I designed and built PicoOS as a way to learn C++ and use some existing Lua knowledge. I used an AI (Claude) as a troubleshooting guide. It checked my code and helped with some of the trickier parts. The design decisions are mine, and I wrote almost all of the code myself.

NOTICE: V0.1 is not ready for the Pico yet, as it still needs flash storage support. You can run this on Windows and MacOS.

## Features

- Command line with file navigation
- Lua prompt: anything that isn't a PicoOS command runs as Lua
- LEdit V0.1, a line-based editor for text files and Lua scripts
- Sets up its own folders and editor on first run.

## Building

1. Download [Lua 5.5.1](https://www.lua.org/ftp/), extract it into the main PicoOS folder and rename it to `lua`.
2. Open the folder in CLion, or any IDE that supports CMake.
3. Set the working directory to the main `PicoOS` folder.
4. Build and run, then type `help`.

## Folder structure

PicoOS relies on a fixed file structure:

```
PicoOS/
├── main.cpp
├── ledit.h       LEdit source code
├── CMakeLists.txt
├── lua/          Lua source code
└── disk/
    ├── apps/     Lua scripts, including any written in LEdit
    ├── files/    Text files written in LEdit
    └── system/   System apps, which LEdit can't open or overwrite
```

## Roadmap

1. 0.1: Runs on macOS and Windows
2. 0.2: Prompt and Lua running on the Pico 2
3. 0.3: Saves files on the Pico 2
4. 0.4: Its own screen and keyboard
5. 1.0: Works on its own, without a computer
6. 1.1: Add a GUI for LEdit
7. 1.2: Add a GUI for PicoOS

## Credits

Uses [Lua](https://www.lua.org), © Lua.org, PUC-Rio, under the MIT License.
