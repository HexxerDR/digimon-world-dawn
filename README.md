# Digimon World Dawn

A complete matching decompilation of **Digimon World Dawn (USA, Nintendo DS)**. The source in this repository compiles to a ROM that is identical to the original, byte for byte.

```
Digimon World - Dawn (USA).nds   SHA-1 0912f0661e98fc4ea18710050c8fbc398271ab1a
```

**This decompilation was made with AI.** Nearly all of the C code, the build scripts and the notes were written by AI models (mostly Claude, by Anthropic). A person directed the work, made the decisions and set the rules. One function was solved with outside help, see [Credits](#credits).

**This repository contains no ROM and no compilers.** You need your own copy of the game. Please don't ask for either.

## Progress

| | |
|---|---|
| Functions decompiled | 8,070 of 8,070 |
| Source files | 524, close to how the original was probably split |
| Shiftable | Yes, code and data can grow or move |
| Names for functions and variables | All of the game's own code, chosen by us from what the code does. Some are still guesses |

![Progress board: every block is green, 8,070 of 8,070 functions match](docs/images/objdiff_board.png)

*Made from objdiff's report. Each block is one piece of code, its area is the size of the code, and green means that it matches the original.*

### Branches

Each branch holds one milestone, complete and on its own.

| Branch | What it is | Good for |
|---|---|---|
| **`main`** | The furthest milestone, now: merged source files that are shiftable, with names and readable code | Romhacks, reading the code |
| [`shiftable`](../../tree/shiftable) | The same files, shiftable, before they got names | Comparing |
| [`merged`](../../tree/merged) | The same 524 source files, before they became shiftable and without names | The plain matching build |
| [`decompiled`](../../tree/decompiled) | One file per function. Only 5,939 functions are built from source there, the rest comes from your ROM | Looking up single functions |

## Building

You need:

- **Windows** (the only system this was tested on) and **Python 3**. No extra Python packages.
- **Your own ROM**, with the SHA-1 above.
- **[dsd](https://github.com/AetiasHax/ds-decomp) 0.12.1**, which takes the ROM apart and packs it again.
- **Metrowerks CodeWarrior for Nintendo DS**, in several versions, because the game was built with several:

| Version | Files needed | Used for |
|---|---|---|
| 2.0/sp1p2 | `mwccarm`, `mwldarm` | Most of the game, linker |
| 2.0/sp1p5 | `mwccarm` | Overlay 2 and a few other files |
| 1.2/sp2 | `mwccarm`, `mwasmarm` | Nintendo SDK, assembler |
| 1.2/sp4 | `mwccarm` | Online libraries, Wi-Fi setup |
| 1.2/base | `mwccarm` | Thumb code of the Wi-Fi setup |
| 1.2/b56 | `mwccarm` | One library file |

Then:

1. Put your ROM in `orig\`. Its name doesn't matter.
2. Put the compilers in `tools\mwccarm\`, for example `tools\mwccarm\2.0\sp1p2\mwccarm.exe`, with the DLLs they came with.
3. Put `dsd.exe` in `tools\`.
4. Unpack the game. This makes everything that is not in this repository from your ROM, such as graphics, sound, maps and event scripts:

```powershell
python configure.py
```

5. Build the ROM. It takes one to two minutes:

```powershell
python build.py
```

At the end it must say `IDENTICAL`. The ROM is `build\dawn.nds`.

Keep the path of the project short. The linker can't open very long paths. Without a dump of the DS ARM7 BIOS, two checksum bytes in the header are copied from your ROM, because they can't be calculated without it.

## Making romhacks

Copy the files you want to change into a folder of your own, with the same path as here, and change the copies. After one normal build, run:

```powershell
python tools\edit_build.py FOLDER --name MYMOD
```

This works with source files (`src\…`, `lib\…`), event scripts (`events\…`, taken from `extract\events`) and the game's own files (for example `dat\sk\16`). Code and data may grow or move, because everything is linked by name.

If you share a romhack, share a patch or your changed source, never a ROM.

### Proof of concept: the Twilight Pack

A small test hack built from this source. It adds a fifth starter pack next to the original four, and a new evolution line: BlackAgumon → Grimmon → ChaosGrimmon → ExoGrimmon. In the original game, the last three exist only as enemies.

| New starter pack | New evolution line | Back to BlackAgumon |
|---|---|---|
| ![Pack selection with the new Twilight Pack: Lunamon, ChaosGrimmon and Coronamon](docs/images/twilight_pack.png) | ![Digivolution route with ChaosGrimmon selected, between Grimmon and ExoGrimmon](docs/images/chaosgrimmon_route.png) | ![Digivolution route with BlackAgumon selected, between Botamon and Grimmon](docs/images/blackagumon_route.png) |

It works in play: the pack can be chosen, and the new line has its own requirements in the digivolution menu. It is not a finished hack. For example, the large sprites overlap parts of the menus.

### How well is it tested?

A ROM in which everything was moved on purpose ran in an emulator next to the original, with the same buttons. About 3,400 screens were compared without finding a difference caused by the moving. That covered the opening, menus, saving, all 26 shops, one entrance of each of the 248 maps the scripts lead to, the farm, digivolution, and nine battles.

**Not tested:** online play, wireless with a second player, most story battles, and quests from start to finish. If you find a crash there, please open an issue.

### Planned tools

The plan is one program for changing the game without programming: you give it your own ROM, make changes, and it builds a new one. Ideas are editors for Digimon and evolutions, starter packs, maps, story, graphics, music and text, plus quality of life switches, a randomizer, and later perhaps a PC version. **None of this exists yet.** If you want to build one of these yourself, go ahead.

## Documentation

| | |
|---|---|
| [docs/RECIPES.md](docs/RECIPES.md) | Matching recipes: what the ROM shows and what the original source had |
| [docs/COMPILER.md](docs/COMPILER.md) | How the compiler works: registers, instruction order, versions, and sources from other projects |

## Folders

| Folder | Content |
|---|---|
| `src` | The game's own code, by topic: battle, menu, farm, script… |
| `lib` | Libraries: Nintendo SDK, Wi-Fi, online, sound, C runtime. Their headers are in `lib/include` |
| `include` | The game's headers, in `include/shared` one per topic: `battle.h`, `farm.h`, `save.h`… |
| `config` | Addresses, names, and the compiler and flags of every file |
| `tools` | Scripts that build and check the ROM |
| `docs` | Documentation and licence texts |
| `orig`, `extract`, `build` | Your ROM, what is made from it, and the result. Never uploaded |

The names are not the original ones. Almost nothing of them is left in the ROM, so we chose names for functions, variables and files by reading the code. Where we are not sure, a comment says "guess". Most functions have their address in the comment in front of them, so you can find them in a debugger. Possible mistakes of the original game are kept as they are, because the source has to give the same bytes.

## Licence

- I don't claim any ownership of this code, or any credit for it. As far as it is up to me, everyone may use, change and share it for any purpose, without asking and without credit (CC0).
- **Code from other projects stays under the terms of those projects**, and their authors do deserve credit. Every such file names its source in the first comment. Details are in [LICENSE.md](LICENSE.md).
- **If you wrote code that is used here and want it removed, open an issue.** It will be replaced by a decompilation of our own.
- Digimon World Dawn belongs to its owners. This is an unofficial fan project, not connected to or approved by Bandai Namco, Nintendo or anyone else involved in the game. Everything here comes without any warranty.

## Credits

**brorge** found a matching version of the shop screen function (overlay 9, `0x022866FC`) on decomp.me.

**Projects whose code is used here.** Nearly all of the about 2,060 library functions come from them:

| Project | Game or code | Licence |
|---|---|---|
| [pret/pokediamond](https://github.com/pret/pokediamond) | Pokémon Diamond / Pearl | None shown |
| ctrl-cheeb-del/pokeheartgold, fork of [pret/pokeheartgold](https://github.com/pret/pokeheartgold) | Pokémon HeartGold / SoulSilver | None shown |
| ntrtwl | Nitro SDK, Wi-Fi, online and system libraries | None shown |
| [fuddlesworth/pokebw2](https://github.com/fuddlesworth/pokebw2) | Pokémon Black 2 / White 2 | GPL-3.0 |
| [Sojews/fossil-fighters-decomp](https://github.com/Sojews/fossil-fighters-decomp) | Fossil Fighters | CC0 |

**Projects used to find library code, compare, or learn how the compiler works**

| Project | Game or code | Licence |
|---|---|---|
| [ReGame-Labs/dwds_decomp](https://github.com/ReGame-Labs/dwds_decomp) | Digimon World DS, same engine as Dawn; some of its names are used here | MIT |
| [7ucina/acww-decomp](https://github.com/7ucina/acww-decomp) | Animal Crossing: Wild World | MIT |
| [liolu/All-nds-decomp-games](https://github.com/liolu/All-nds-decomp-games) | About 60 DS games | CC0 |
| [tangosdev/sm64ds-decomp](https://github.com/tangosdev/sm64ds-decomp) | Super Mario 64 DS | MIT |
| [ai-tdd-labs/mkds-decomp](https://github.com/ai-tdd-labs/mkds-decomp) | Mario Kart DS | MIT (its tools and notes) |
| [Yokimitsuro/khdays-decomp](https://github.com/Yokimitsuro/khdays-decomp) | Kingdom Hearts 358/2 Days | CC0 |
| [zeldaret/st](https://github.com/zeldaret/st) and [zeldaret/ph](https://github.com/zeldaret/ph) | Zelda: Spirit Tracks and Phantom Hourglass | CC0 |
| [pret/pokeplatinum](https://github.com/pret/pokeplatinum) | Pokémon Platinum | See project |
| [pret/pmd-sky](https://github.com/pret/pmd-sky) | Pokémon Mystery Dungeon: Explorers of Sky | See project |
| [nitrocaster/GameSpy](https://github.com/nitrocaster/GameSpy) | GameSpy SDK | BSD-3-Clause |

**Tools:** dsd (ds-decomp), objdiff, decomp.me, Ghidra, capstone and pyelftools. The layout of this repository follows [TWEWY](https://github.com/Yotona/twewy) and [pokebw2](https://github.com/fuddlesworth/pokebw2).

Thank you to everyone who works on DS decompilations and shares it. If a credit is missing or wrong, please open an issue.
