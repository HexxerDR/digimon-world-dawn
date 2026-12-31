# How mwccarm works

What we learned about Metrowerks CodeWarrior for the Nintendo DS (`mwccarm`, `mwasmarm`, `mwldarm`) while matching Digimon World Dawn. For the practical side, from symptom to fix, see [RECIPES.md](RECIPES.md).

**Where this comes from.** We compiled small test functions, watched the compiler work with a debugger, and compared the results with thousands of matched functions. Numbers such as "14" and "100" were read from the compiler and confirmed with tests. Unless noted, everything is about **2.0/sp1p2 with `-O4,p` and ARM code**. What we only suspect is marked as such. Sources from other projects are listed at the end.

## Contents

1. [Which version built what](#which-version-built-what)
2. [Command line](#command-line)
3. [The order of the steps](#the-order-of-the-steps)
4. [Choosing registers](#choosing-registers)
5. [Values that don't fit](#values-that-dont-fit)
6. [Ordering instructions](#ordering-instructions)
7. [The 100-instruction cut](#the-100-instruction-cut)
8. [Conditional instructions](#conditional-instructions)
9. [What the optimiser does and doesn't do](#what-the-optimiser-does-and-doesnt-do)
10. [Data](#data)
11. [Version 1.2](#version-12)
12. [Linker](#linker)
13. [Sources from other projects](#sources-from-other-projects)

## Which version built what

A DS game is not built with one compiler. The libraries came ready-made from Nintendo and others, built with their own versions.

| Version | Code in this game |
|---|---|
| 2.0/sp1p2 | most of the game: main program `0x020198B0`–`0x02082858`, `0x020C9FC0`–`0x020CA004` and from `0x020CA054`, and all overlays except 2 and 3. Also the linker |
| 2.0/sp1p5 | overlay 2 and a few other files |
| 1.2/sp2 | Nintendo SDK: main program below `0x020198B0`, `0x02082858`–`0x02093990`, `0x020C29EC`–`0x020C9FC0`, and the code in ITCM |
| 1.2/sp4 | online libraries `0x02093990`–`0x020C29EC`, `0x020CA004`–`0x020CA054`, and overlay 3 (Wi-Fi setup) |
| 1.2/base | Thumb code of overlay 3 |
| 1.2/b56 | one library file, `g2d_CharCanvas.c` |

The version of every file stands in `config/usa/files.json`.

**How to tell them apart**

| Sign | Version |
|---|---|
| Function ends with `ldm sp!,{…,lr}; bx lr` | 1.2/sp2 and older |
| Function ends with `ldm sp!,{…,pc}` | 1.2/sp4 and all 2.0 |
| Thumb function ends with `pop {r3}; bx r3` | 1.2/base family |
| Two neighbouring loads become `ldmib` | 2.0, not 1.2 |
| Named variables get registers in reverse | 1.2, see [Version 1.2](#version-12) |

If only the place of the literals differs, try the other 2.0 versions before you touch the code.

## Command line

```
mwccarm -c -proc arm946e -interworking -nostdinc -enum int -char signed -O4,p
        -w off -w illpragmas -i include -I- -i include -o file.o file.c
```

| Extra flag | When |
|---|---|
| `-thumb` | Thumb code |
| `-ipa file` | files whose variables or tables are sorted over the whole file, see [Data](#data) |
| `-str noreuse` | files in which equal strings are stored twice |
| `-lang c99`, `-gccinc`, `-char unsigned` | some library files |

An unknown `#pragma` is ignored **without a warning**, so check the spelling. `#pragma scheduling off` doesn't exist in 2.0.

## The order of the steps

1. **Front end:** reads the source, folds constants, moves values that are used once to the place of their use, shares repeated expressions, turns multiplications in loops into additions.
2. **Code generation:** one statement after the other. The [100-instruction cut](#the-100-instruction-cut) happens here.
3. **First ordering** of the instructions, before registers are chosen.
4. **Registers** are chosen. If they don't suffice, values move to the stack and it starts again.
5. **Known values:** a constant that is already in a register is not loaded again.
6. **Branches:** equal ends of two arms are merged, then short arms become [conditional instructions](#conditional-instructions).
7. **Second ordering**, only of blocks that changed after step 3.

That explains why a small change in the source can have an effect far away: it moves a cut or an order that later steps build on.

## Choosing registers

The compiler colours a graph: every value is a node, and two values that are needed at the same time are connected.

1. Every value gets a number.
2. The compiler goes through them by number and removes each value with fewer than 14 neighbours. What is left waits for the next round.
3. Registers are given in reverse: last removed, first served. So values of a later round come first, and within a round the highest number does.
4. Each value takes the **lowest free register**.

**The numbers, from low to high.** Values further down the list choose first:

| Kind of value | Order inside |
|---|---|
| Parameters that are still needed after a call | the last parameter chooses first |
| Temporaries of the optimiser: shared expressions, small types read again in a later block, later lives of a variable that is used again | newest have the lowest number |
| Named local variables | 2.0: the **first** declared chooses first |
| Temporaries of the code generator: results of calls, `load + 1`, address of a sub-struct, literals moved out of a loop | the latest chooses first |

**Free registers are taken in this order:** r0, r1, r2, r3, then a register from r4 up that is already in use elsewhere in the function, then ip, then lr, and only then a new register from r4 up.

- A variable that is set once from a call result counts as a code generator temporary, not as a named local.
- `p[n++]` and `*p++` inside an expression turn the variable into an optimiser temporary.
- A parameter copied to a local is the parameter again. The copy does nothing.
- Not important by themselves: number of uses, order of uses, how deep in a loop.

## Values that don't fit

- The value with the lowest *cost / neighbours* goes to the stack. The cost is `2 × reads + writes − copies`, and each loop level counts eightfold.
- With equal results, the first declared local goes first.
- Places on the stack are given by number, from the bottom up: parameters, optimiser temporaries, then named locals in reverse declaration order.
- Constants and addresses don't get a place on the stack. They are made again.
- **Small types on the stack keep their order against other memory accesses. `s32` doesn't.** This is often the reason for a store that is one line off.

## Ordering instructions

The scheduler works block by block. Nothing passes a call.

| Instruction | Result ready after |
|---|---|
| Loads, literals, address of a local, multiplications | 2 cycles |
| Calls | 3 |
| Everything else | 1 |

From all instructions that are ready, it takes the one that

1. is already late, then
2. makes the most others ready, then
3. has the longest chain behind it, then
4. comes first in this list: register copy, store or compare, arithmetic, load, constant, then
5. stands first in the source.

**With 14 or more live values in a block it changes its rule** and takes what frees the most registers, else the order of the source. Every call in the block adds to that number. So from about the fourth call in a straight line, arguments come in plain order.

**What may pass what**

- Two accesses to *different* named globals may be swapped.
- Two accesses to the same global object keep their order if they could overlap. The declared size of the object decides that.
- Any access through a pointer keeps its order to all other pointers and globals.
- Different fields of a typed struct don't block each other. The same bytes written through casts of a `u8` array do.

**Arguments** are generated in the order: stack arguments, then r0 to r3. Arguments with a call or `?:` come before all others, and conversions to a small type come last.

## The 100-instruction cut

Before each statement, the code generator looks at the current block. If it already holds **more than 100 instructions, a new block starts**. 100 is still allowed, 101 isn't. Instructions never move across this border, so its place decides the order around it.

The count is taken before unnecessary instructions are removed, so a block looks shorter in the end, often 60 to 70 instructions.

| Source | Counts as |
|---|---|
| Call | 1 |
| Constant argument | 2 |
| Argument from a register | 1 |
| Result of a call, **even if ignored** | 1 |
| Result kept in its own local | 1 more than using it directly |
| Store of a constant to a struct on the stack | 2 |

**This is why return types matter.** A function that is declared `void` although it returns a value makes every call count one less. After enough calls the cut falls at another statement, and the code there has another order.

A block is ordered a second time, now with real registers, if anything in it changes after the first pass: the address of a local is taken, a value moves to the stack, a copy disappears, a tail call is made, or blocks are merged.

## Conditional instructions

An arm becomes conditional (`movne`, `streq`…) if

- it has at most **three** instructions *including* its closing branch, and
- the shape is a plain `if` or `if/else` whose arms meet at the same place.

Details that matter in practice:

- Equal ends of both arms are merged *before* this. `x = c ? A : B;` becomes one store. To get two conditional stores, each arm needs its own `return`.
- `if (a || b) return;` has a return block with two entries. The code behind it then stays branched. Two separate `if`s don't have that.
- In the last case of a `switch`, `return;` counts as one more instruction than `break;`.

## What the optimiser does and doesn't do

**It does**

- forget every value read through a pointer after any call and any store through a pointer. Fields of a global struct that is accessed directly survive stores to other globals and other fields;
- turn `S *p = &g;` back into the global;
- move constants and addresses out of loops that contain calls;
- build a `switch` with three dense cases as compares, with four as a jump table from 0;
- keep the constants of a comparison as written: `x < 0x41` and `x <= 0x40` differ.

**It doesn't**

- unroll loops with a fixed count. A run of stores that looks unrolled is usually `__clear`;
- treat `x += y` and `x = x + y`, `for` and `while`, `i++` and `++i` differently, in small functions at least. In big ones they can decide a tie.

**One aligned object switches it off.** If a function touches an object with `__attribute__((aligned(4)))` or more, the main optimiser is off for the *whole function*. No constants move across blocks, no expressions are shared, loops are not rotated, and multiplications in loops stay. This affects functions that use the SDK's message buffers and stacks, and it is easily mistaken for another optimisation level.

**Inline functions** leave traces: arguments are worked out from last to first, a `const` parameter is not merged back into its uses, and their variables count as temporaries.

## Data

- Without `-ipa file`, tables stand in the order of the source, and unused ones stay. With it they are sorted by size and unused ones are dropped.
- Variables defined with `= 0` are reached from one shared address. Variables without a start value get one address each and stand in reverse order.
- Two addresses for the same object in one function are a sign of a `static` with a start value.
- Several functions of the same file only get the right data order when they are compiled together. That is one way to find out which functions belonged to one file.

## Version 1.2

The rules for registers, ordering and the 100-instruction cut are the same as in 2.0. The differences we found:

- **Named locals choose in reverse: the last declared gets the lowest register.** Locals of inner blocks come after all outer ones.
- Optimiser temporaries choose *before* named locals, not after them.
- Shared expressions and loop constants are found again in a late step, so constants often sit in high registers.
- Neighbouring loads are not joined to `ldmib`.

## Linker

- `mwldarm` changes `bl` to `blx` when the target is Thumb code. This is not visible in the object file.
- It removes code that nothing refers to. The linker script has to list every section under `KEEP_SECTION` to stop that.
- It can't open paths longer than about 250 characters. If it says that a file wasn't found although it is there, move the project to a shorter path.
- The checksum of the first 16 KB in the ROM header needs data from the console's ARM7 BIOS. Without it, the build copies those two bytes from your ROM.

## Sources from other projects

These helped us, and go further on some topics. Notes about the GameCube and Wii compilers fit surprisingly well, because the front end and the way registers are chosen are related. The processor is a different one, so test before you rely on them.

| Source | About |
|---|---|
| [pokebw2: matching.md](https://github.com/fuddlesworth/pokebw2/blob/main/docs/matching.md) | the most complete guide for DS mwccarm, mostly Thumb |
| [fossil-fighters-decomp: matching-idioms.md](https://github.com/Sojews/fossil-fighters-decomp/blob/main/docs/matching-idioms.md) | DS, 2.0, Thumb |
| [sm64ds-decomp: mwccarm-codegen.md](https://github.com/tangosdev/sm64ds-decomp/blob/main/notes/mwccarm-codegen.md) | DS, ARM, many small tricks |
| [nintendogs-decomp](https://github.com/chasmlol/nintendogs-decomp) | DS, same compiler family |
| [dqix-decomp-kit, pull request 520](https://github.com/ZevyaDev/dqix-decomp-kit/pull/520) | DS, how registers are chosen |
| [mwcc-debugger](https://github.com/cadmic/mwcc-debugger) | GameCube, shows the compiler's register choice for a function |
| [sms: AGENT_MATCHING_TIPS.md](https://github.com/doldecomp/sms/blob/main/docs/AGENT_MATCHING_TIPS.md) | GameCube, optimiser and inlining rules |
| [tww: regalloc.md](https://github.com/zeldaret/tww/blob/main/docs/regalloc.md) | GameCube, choosing registers |
| [melee](https://github.com/doldecomp/melee) | GameCube, large collection of matched code |

Some of what is written there about pragmas and forced matches goes against [our own rules](RECIPES.md#14-what-not-to-do).
