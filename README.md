# Digimon World Dawn: merged

This branch is one milestone of the matching decompilation of **Digimon World Dawn (USA, Nintendo DS)**: all 8,070 functions, merged into 524 source files that are close to how the original was probably split. It builds a ROM that is identical to the original.

**The furthest milestone is on the [`main`](../../tree/main) branch.** Use that one for romhacks: here, code and data can't move yet. The text there also covers the project as a whole, credits included.

This decompilation was made with AI, directed by a person. This branch contains no ROM and no compilers. You need your own copy of the game (SHA-1 `0912f0661e98fc4ea18710050c8fbc398271ab1a`).

## Building

You need Windows, Python 3, [dsd](https://github.com/AetiasHax/ds-decomp) 0.12.1 and Metrowerks CodeWarrior for Nintendo DS:

| Version | Files needed |
|---|---|
| 2.0/sp1p2 | `mwccarm`, `mwldarm` |
| 2.0/sp1p5, 1.2/sp4, 1.2/base, 1.2/b56 | `mwccarm` |
| 1.2/sp2 | `mwccarm`, `mwasmarm` |

1. Put your ROM in `orig\`. Its name doesn't matter.
2. Put the compilers in `tools\mwccarm\`, for example `tools\mwccarm\2.0\sp1p2\mwccarm.exe`, with the DLLs they came with.
3. Put `dsd.exe` in `tools\`.
4. Unpack the game:

```powershell
python configure.py
```

5. Build the ROM. It takes one to two minutes and must end with `IDENTICAL`:

```powershell
python build.py
```

The ROM is `build\dawn.nds`. Keep the path of the project short, the linker can't open very long paths.

## Folders

| Folder | Content |
|---|---|
| `src` | The game's own code, by topic |
| `lib` | Libraries. Their headers are in `lib/include` |
| `include` | The game's headers |
| `config` | Addresses, names, and the compiler and flags of every file |
| `tools` | Scripts that build and check the ROM |
| `docs` | [Matching recipes](docs/RECIPES.md), [how the compiler works](docs/COMPILER.md), licence texts |

## Licence

See [LICENSE.md](LICENSE.md). The work of this project is free to use without credit (CC0). Code from other projects stays under the terms of those projects, and every such file names its source.
