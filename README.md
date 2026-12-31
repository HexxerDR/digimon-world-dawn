# Digimon World Dawn: decompiled

This branch is the first milestone of the matching decompilation of **Digimon World Dawn (USA, Nintendo DS)**: one C file per function. Use it to look up or compare single functions.

**The furthest milestone is on the [`main`](../../tree/main) branch.** The text there also covers the project as a whole, credits included.

This decompilation was made with AI, directed by a person. This branch contains no ROM and no compilers. You need your own copy of the game (SHA-1 `0912f0661e98fc4ea18710050c8fbc398271ab1a`).

## What is built from source

The ROM of this branch is identical to the original, but **only partly built from source**:

| | |
|---|---|
| Built from the files in `src` | 5,939 functions |
| Cut from your ROM | The other 2,131 functions, nearly all of them library code, and all tables, texts and variables of the program |

So the identical ROM doesn't prove here that everything was rebuilt. The branches [`merged`](../../tree/merged) and [`main`](../../tree/main) do prove it: all 8,070 functions and the tables of the program come from source there.

71 of the 2,131 are decompiled too, but only fit together with the rest of their source file:

- 35 define variables of their own. Their files are in `src` and get compiled, but their bytes come from your ROM.
- 36 only match inside their whole source file, so they have no file here.

Both groups are built from source in the other two branches.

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

5. Build the ROM. It takes a few minutes and must end with `IDENTICAL`:

```powershell
python build.py
```

The ROM is `build\dawn.nds`. Keep the path of the project short, the linker can't open very long paths.

## Folders

| Folder | Content |
|---|---|
| `src` | One file per function, in a folder for each part of the program: `arm9`, `itcm` and the overlays `ov00` to `ov17`. The file name is the address |
| `include` | Headers |
| `config` | Addresses, names, and the compiler and flags of every file |
| `tools` | Scripts that build and check the ROM |
| `docs` | [Matching recipes](docs/RECIPES.md), [how the compiler works](docs/COMPILER.md), licence texts |

## Licence

See [LICENSE.md](LICENSE.md). The work of this project is free to use without credit (CC0). Code from other projects stays under the terms of those projects.
