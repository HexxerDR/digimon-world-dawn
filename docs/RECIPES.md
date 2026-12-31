# Matching recipes for mwccarm

What the ROM shows, what the original source had, and what to change in the C. Collected while matching all 8,070 functions of Digimon World Dawn. The game uses CodeWarrior 2.0 and 1.2 for the DS with `-O4,p`, so most of this should help with other DS games of that time too.

How the compiler makes these decisions is explained in [COMPILER.md](COMPILER.md).

**How sure is it?** Rows with an address in *Seen in* gave a match, or at least got closer, in that function. Rows without one come from small test functions. "2.0" means 2.0/sp1p2 unless noted. "Ours" is the code your C gives now. If a cause doesn't fit the ROM's instructions, it is not your cause.

## Contents

1. [Order of work](#1-order-of-work)
2. [Is the C right?](#2-is-the-c-right)
3. [Calls and prototypes](#3-calls-and-prototypes)
4. [Types and extensions](#4-types-and-extensions)
5. [Structs, copies and clears](#5-structs-copies-and-clears)
6. [Globals and literals](#6-globals-and-literals)
7. [Branches and predicated code](#7-branches-and-predicated-code)
8. [Switches](#8-switches)
9. [Loops](#9-loops)
10. [Registers](#10-registers)
11. [Instruction order](#11-instruction-order)
12. [Stack slots](#12-stack-slots)
13. [Functions with the optimiser off](#13-functions-with-the-optimiser-off)
14. [What not to do](#14-what-not-to-do)

## 1. Order of work

Most functions that seemed to be compiler puzzles were not. The C was slightly wrong, and the register differences went away once it was right.

1. **Check the compiler version first.** If a whole block of functions fails in the same way, it is probably the wrong version. One file of a library can have its own.
2. **Check the size of the function.** Function lists from a disassembler are sometimes too short or run into the next function.
3. **Read the whole ROM listing next to the C.** Compare every branch target, constant, argument and called function.
4. **Look for a twin.** A function that is already matched and calls the same things often has the same shape.
5. **Library code: start from the library's source.** Don't tune a transcription of it by hand.
6. **Rewrite rough transcriptions** with real structs, `switch`, `for`, bitfields and floats, in the order of the ROM.
7. **Fix size and structure before registers.** Registers often fall into place by themselves.
8. **Only then use sections 10 to 12.**

- A low count of differing words doesn't prove that the C is right. One function had 30 differing words with a loop that counted wrongly; the correct loop had 52, and only that one could lead to a match.
- If all rows are the same but the function still differs, look at the branch targets.
- Test the compiler versions again once the C has become correct. "Every version was tried" is only true for the C of that day.

## 2. Is the C right?

Mistakes that were common in our own first versions:

- An argument was dropped, usually the last one. Parameters that are only passed on look as if they were not there.
- A table or save block was split over several `extern` symbols although it is one struct.
- One variable was split in two, or two variables were joined in one.
- `s32` was used where the ROM keeps an `s16`.
- A field was kept in a local although the ROM reads it again each time, or the reverse.
- A test was inverted, or nested one level too deep.
- Pointers that walk through a table were written by hand where the original simply used `t[i][j]`.
- `volatile` was used to force an order that really came from the size of an object.
- The value a function returns was ignored although the next call uses it.

## 3. Calls and prototypes

Wrong prototypes were the most frequent single cause. Compare each one with the called function itself and with all its other callers.

| ROM shows | Original had | Seen in |
|---|---|---|
| A tested value sits in r0 before a call: `ldr r0,[r4,#n]; mvn r1,#0; cmp r0,r1`, ours uses r1 | The next call takes that value: `if (p->h == -1) return; f(p->h);` | ov07 0x02285FA0 and 21 others |
| A field test uses r1 although r0 is free | The value is the second argument of the next call | ov06 0x0228BFA8 |
| A jump table reads the state into r1, ours into r0 | r0 still holds the parameter, because the first call in some case takes it | ov13 0x022A8898 |
| r0 is avoided right after a call | The function returns the result of that call | |
| An argument is set up later than ours | That parameter is narrow (`s16`, `u8`…). Narrow arguments are converted after all loads | |
| Extra `lsl #16; lsr #16` after a call in ours | The called function returns `u16`, not `s32` | |
| The result sits in r4 or higher and is copied to r0 at every return | The function itself returns the narrow type | arm9 0x0205498C |
| In a long run of calls, one argument order or register is off | A called function was declared `void` although it returns something. Each ignored result still counts, see [COMPILER.md](COMPILER.md#the-100-instruction-cut) | ov08 0x022898B4, ov07 0x02290600 |
| `push {r0-r3}` at the start | A struct passed by value, a variadic function, or (1.2) the address of a parameter is taken | |
| Several words copied to the stack for one call | A struct by value. 20 bytes in this example | ov08 0x0228AA34 |
| `blx` where ours has `bl` | Nothing to fix. The linker does this when the target is Thumb code | |
| A stack argument or index is worked out before a call whose result is another argument | That call stands inside the argument list | ov17 0x022A5BC4 |
| Index arithmetic is worked out again after an inner call | The inner call has its own statement | ov13 0x022A6284 |

## 4. Types and extensions

| ROM shows | Meaning |
|---|---|
| `lsl #16; asr #16` / `lsl #16; lsr #16` | conversion to `s16` / `u16` |
| `lsl #24; asr #24` / `and #0xff` | conversion to `s8` / `u8` |
| `ldrsh`, `ldrh`, `ldrsb`, `ldrb` | field is `s16`, `u16`, `s8`, `u8`. A load goes straight to the type of its *destination*, so also check the variable |
| `mvn #0` stored to a small field | a signed field set to -1. `0xFFFF` as a literal means `u16` |
| `mov r0,#0xB5; sub r1,r0,#0xB6` | just -1, made from a constant nearby |
| `and rX,#0xff` instead of reading a byte again | bitfields in one byte: `x.a = 1; x.b = 1;` |
| Pairs of `lsl`/`lsr` on one word | bitfields |
| `asr #2; add .., lsr #29; lsl #13; asr #16` | signed `/ 8`, then `s16` |
| Calls to the division helpers | `/` or `%` with the right sign. Never call them by hand |
| Calls to float helpers | ordinary `float` arithmetic |
| `smulbb` | an explicit multiplication of 16-bit values, or `x *= -1` |
| Two values joined by `add` in another order | `x += 0.4f` and `x + 0.4f` differ: the first keeps `x` as first operand |

More of these, with a cause that is less obvious:

| ROM shows | Original had | Seen in |
|---|---|---|
| `moveq rX,#0` before `movne rX,#1` | The two results are enum constants, not `#define` numbers | arm9 0x020C57FC |
| One argument of an SDK inline is loaded early | That parameter is an enum. Enum values are not moved to their use | ov00 0x021FFEF0 |
| `tab[i + k]`: `k` is folded into the address | `i` is `long`. With `int` the sum is made first. Same size, different result | |
| base + A, then + i, then + B | One term is `long`, the others `int`; they are not regrouped | arm9 0x020682C4 |
| The step of an expression made from a parameter is repeated | The parameter is narrow, so the expression is not shared | arm9 0x020682C4 |
| `x % 100` and a second division | written as `%`; `x - x / 100 * 100` shares the quotient | |
| Two registers swapped after `acc = (u16)(acc + k)` | `acc += k`. The cast splits the variable in two | ov09 0x0228D910 |

## 5. Structs, copies and clears

| ROM shows | Original had | Seen in |
|---|---|---|
| Inline zero fill: `mov r0,#0; mov r1,r0…; stm rX!,{..}` on a global | the compiler's own `__clear(&g, sizeof(g))`. The pointer needs a real type; with `void *` it becomes a call | ov07 0x022A30C4, ov00 0x0220062C |
| Zero fill with four `strb` per round | `__builtin__clear(...)` | arm9 0x0205AD1C |
| `ldrb; ldrb; add #2; strb; strb` loop | assignment of a byte-aligned struct, or an inline `__memcpy(dst, src, n)` | ov07 0x0228D870 |
| Two addresses made first, then bytes copied in pairs | inline `__memcpy`. A struct assignment addresses the stack directly | arm9 0x0201AD6C |
| Records moved down by one in a loop | `__memcpy(&t[i], &t[i + 1], sizeof t[i])` | ov09 0x02289EF8 |
| Source and destination registers of a table copy swapped | `__memcpy` puts the destination first, a struct assignment the source | ov13 0x022A85D0 |
| Text copied byte by byte | `__memcpy(p, "text", sizeof "text")` | arm9 0x0201B36C |
| Small table copied from read-only data to the stack | a local array with values: `u8 a[4] = {3, 4, 5, 7};` | arm9 0x02079F4C |
| `ldrh; ldrh; strh; strh` | assignment of a struct with two `s16`. Copying field by field gives load, store, load, store | |
| Stores of constants to a stack struct in a strange order | the fields simply set in offset order; the scheduler mixes them | ov07 0x02285E6C |
| Zero stores in descending order from one register | a chained reset: `p.a = p.b = p.c = 0;` | ov13 0x022A570C, ov02 0x0222EC78 |
| A copied struct that seems unused, right before a call | the by-value argument of that call | |
| Sprite attributes built with masks | the SDK's inline functions, or a union with bitfields | |

`__clear`, `__memcpy` and `__builtin__clear` are built into the compiler and need no declaration.

## 6. Globals and literals

How a global is *declared* changes the code of every function that uses it.

| ROM shows | Original had | Seen in |
|---|---|---|
| Two literals a few bytes apart, ours has one and adds an offset | two separate variables, so two `extern` symbols | arm9 0x02047484 |
| One literal kept over a call, plus an offset | one object: an array or struct with both parts | |
| All literals are loaded first in ours, the ROM mixes loads and stores | the separate symbols are fields of one struct. Accesses to one object keep their order | |
| A load passes the stores to another global, or doesn't | the declared **size** of the object is wrong. Give it its real size, or split what is really two variables | arm9 0x020CC61C, ov07 0x0229DE7C |
| Loads around a table are in another order | the table was declared without a size (`t[]`) or as `t[1]`. Declare the real number of entries | ov02 0x0224DFCC, arm9 0x02054304 |
| A read-only table is read once before a loop that stores | the table is `const` | ov01 0x021FB05C |
| Two literals with the *same* address, one for single accesses, one for loops | a `static` of the same file with a start value (`= { 0 }`) | arm9 0x02029E30 |
| Several variables behind one literal, sizes rising | separate variables of the same file, each defined with `= 0` | arm9 0x0205CEC0, 0x020820F0 |
| A constant is stored before an earlier store to a global | the global is a `static` inside the function | |
| A global pointer is read again before every use | member access at every use, no pointer in a local. Any call and any store through a pointer makes the compiler forget what it read | ov07 0x02299EFC |
| The global pointer stays in a register | a local: `Battle *b = g_Battle;` | |
| The base is loaded before a call on the right-hand side | an inline function that returns the pointer | arm9 0x020DE6F0 |

## 7. Branches and predicated code

The compiler turns a branch into conditional instructions (`moveq`, `strne`) only when the arm has **at most three instructions, its closing branch included**, and the shape is a plain `if` or `if/else`.

| ROM shows | Original had | Seen in |
|---|---|---|
| Two conditional stores, one per arm; ours has one store of a chosen value | a `return;` in each arm: `if (c) { x = A; return; } x = B; return;` | ov12 0x022A8978 |
| A short arm that is branched around, ours is predicated | the guards are one test: `if (a \|\| b) return;` | arm9 0x020618F0 |
| The reverse | two separate `if`s | |
| A short arm predicated in front of a long one | one `if/else` whose short arm is the `else` | ov07 0x02299984 |
| Branch to the final `return 0`, ours has a copy of the epilogue | the work stands inside the `if`: `if (f()) { …; return r; } return 0;` | ov08 0x02288E80 |
| `mov rX,#0; movgt rX,#5` | `x = 0; if (c) x = 5;` | |
| `movgt #5; movle #0` | `x = c ? 5 : 0;` | |
| `add #0xf6` and one compare for a range | `x == 10 \|\| x == 11 \|\| x == 12` | |
| A second test that can never fail | the source tested twice: `if (p == 0) return; if (p != 0) f();`, or `a < 5 \|\| (a >= 5 && b < 5)` | arm9 0x020D9BE0, ov02 0x0224E8CC |
| Only one branch target differs | a statement stands after the `if/else`, not in one of the arms | arm9 0x02055020 |
| `cmp rP,rZ` in ours, `cmp rP,#0` in the ROM | `if (p)` instead of `if (p != NULL)` | arm9 0x020DF1EC |
| The right-hand field of a comparison is loaded first | write it the other way round: `b > a` | arm9 0x0203154C |
| A test made as 0 or 1 in a register, then compared | the test stands in an inline function that returns `BOOL` | |

`if (a && b)`, nested `if`s and `if (!a || !b) return;` give the same code, so there is nothing to find there.

## 8. Switches

| ROM shows | Meaning |
|---|---|
| Bodies placed after all the tests | a `switch`, not a chain of `if`s |
| `cmp #K; bgt; bge` with a case value in the middle | one `switch` holds *all* cases. The tests form a balanced tree, and empty cases count too |
| Compares without any code | empty cases: `case 1: case 2: break;` |
| Jump table | four or more dense cases. Three give compares. The table starts at 0, so the low values must be there, even if they do nothing |
| Order of the bodies | the order in the source |
| The last body is predicated into the last compare | it ends with `break;` or nothing. `return;` adds a branch and makes it too long |
| The last block is reordered in ours | the same cause: remove the `return;` at the end (arm9 0x020D9D34) |

## 9. Loops

| ROM shows | Original had | Seen in |
|---|---|---|
| `mla` once, then offsets | `T *p = &tab[i];` | |
| `mul` kept, each field indexed | `tab[i].field` at every use, no pointer | arm9 0x02030C64 |
| `ldr r0,[r6],#4` | `*p++`. `p[i]` gives `ldr r0,[r6,r4,lsl #2]` | |
| An unrotated loop: `while (i < N && c) i++;` doesn't match | `for (i = 0; i < N && c; i++) {}` | arm9 0x020CD184 |
| A value is loaded after the entry test of the loop | it is read inside the guard: `if (j < n) { len = …; do {…} while (j < n); }` | ov03 0x0222E2A8 |
| Steps at the end in a fixed order | all steps in the `for` header in that order: `for (…; …; n += 2, i++)` | ov12 0x022AA9E4, ov03 0x022334A8 |
| The pointer step stands before the compare | the same step at the end of both arms of an `if/else` in the body | ov02 0x02246D8C |
| Two similar loops, the second with other registers | the second loop has its own variables, for one or all of them | ov02 0x022514C4 |
| The reverse: late registers in later loops | one variable is used again in all loops | ov02 0x0224CFB0 |
| A counter that is stepped but never read | an argument written `x * 2` next to it. The compiler made a second counter for it | ov13 0x022A905C |
| An offset is kept as a variable of its own | don't write it: `j * w` in the source, the compiler makes the offset itself | arm9 0x0205045C |
| The loop is entered by a jump to the test at the bottom (2.0) | the optimiser is off, see section 13 | |

## 10. Registers

Only for code whose instructions are the same already. First find out **what** the two exchanged values are: look at the instruction that first writes each register. `mov rX,r0` after a `bl` is a call result, `ldr` is a load, `mov rX,r0`…`r3` before any call is a parameter.

### Registers that survive calls (r4 and up)

| ROM shows | Cause | Change |
|---|---|---|
| A loaded value has the lower register, a call result the higher one; ours the reverse | our load sits in a named local. Compiler-made values are placed before named locals | use the load inside the expression: `a = f() + G->x;` |
| The same pair the other way round | our load is part of an expression, the original had a local | give it its own local |
| Two call results exchanged | the *later* call gets the *lower* register | swap the calls, if they are independent |
| Two named locals exchanged | 2.0: first declared, lowest register. **1.2: last declared, lowest register** | swap the declarations |
| Swapping the declarations changes nothing | one of them is not a named value any more. A small type that is read again in a later block, `p[n++]`, or a second life of the same variable makes it a temporary | make it a 32-bit local (`s32 off = (u16)(a & 0x3fff);`), take the step out of the expression, or give the later use its own variable |
| A parameter in the wrong register | parameters come last; the last parameter gets the lowest register | check the prototypes. If it is lower than the locals, the original used it as a variable |
| Everything is shifted by one | a value is live too long or too short | look for a missing argument, or a variable with two jobs |

These do **not** matter by themselves: order of first use, number of uses, `x += 1` against `x = x + 1`, `for` against `while`.

### Registers r0 to r3, ip and lr

| ROM shows | Cause | Change |
|---|---|---|
| `add rD,rA,rB,lsl #k` with the first two exchanged | the operands keep the order of the source here | `(y << 2) + x` against `x + (y << 2)` |
| A value that feeds a sum is loaded early but gets a higher register | it had its own statement on a variable that is set twice | `s = L; s = a + s + b;` (arm9 0x020DB47C) |
| Constants made right before each store, ours makes all first | the fields belong to a typed struct, not to a byte array with casts | `g.hca = 8;` (arm9 0x02063A24) |
| A few values of a box or point in the wrong registers | a small local array: `s32 rect[4]` | ov00 0x022061BC |
| ip or lr where ours has r0 to r3 | an argument for the next call already occupies them | look at the statements around that call |

## 11. Instruction order

First check sections 3 and 6. A wrong return type or a wrong object size looks exactly like a problem of order.

| ROM shows | Cause | Change |
|---|---|---|
| Two independent stores, loads or constants exchanged | ties follow the source | swap the two statements |
| A load stands above a store, ours below, or the reverse | the compiler may only swap them if they can't touch the same object | declare them as separate objects, or as one (section 6) |
| Late in a long run of calls the arguments come in plain order | many values are live, and the scheduler changes its rule | check the number of calls and arguments before it, and the return types |
| The first part of the block is right, the end is not | the block was cut at another statement | return types of the called functions, `size = f() >> 1; g(size);` with its own local (ov11 0x022A6FE4) |
| Something is computed before a call, ours does it after | values used once are moved down to their use | use it before the call as well, or build it in steps |
| One of two arms' common instructions stands before the test | both arms do it; the compiler moves it up | write it in both arms (ov13 0x022A7778) |
| A store next to a variable that lives on the stack is off by one | the type of the stack variable: `u8` or `s16` instead of `s32`, or the reverse | ov02 0x0223DDC4, ov00 0x021FD6E0, ov12 0x022A76B4 |
| The arguments of an inline function are loaded in reverse | inline arguments are worked out from last to first | the original used an inline function there (arm9 0x0203154C) |

Nothing is ever moved across a call.

## 12. Stack slots

- From the bottom up: arguments for calls, values that didn't fit in registers, then arrays and variables whose address is taken.
- Among values that didn't fit: parameters are lowest, then temporaries, then named locals in *reverse* declaration order. So a named local above a temporary in ours, but below it in the ROM, was not a named local.
- If the wrong value of two equal ones is moved to the stack, declare the one the ROM moves first.
- Arrays: the largest is highest; with equal sizes the first declared is higher.
- `push {r3, …}` without `sub sp` is only padding, or a local of 4 bytes.

## 13. Functions with the optimiser off

Some functions look as if they were compiled without optimisation: constants stay in variables, equal arms are not merged, loops are entered by a jump to their test, tables are indexed by `mul` in every round.

The reason is not a compiler option. If a function uses **any object with `__attribute__((aligned(4)))`** or more, mwccarm 2.0 turns its main optimiser off for that whole function. Examples are the pools and message buffers of the SDK's threads, which are aligned to 32 bytes.

- Put the attribute on the object that all of those functions share, and only if the ROM shows these signs. Don't use it just because the count gets lower.
- In such functions a pointer offset is not folded: `base + k * 2 + off` and `base[k].field` give different code.
- Seen in ov09 0x0228A050 and ov08 0x02287BA8.

## 14. What not to do

These can make a function match without being what the original programmers wrote. We didn't accept them, except where the ROM itself showed that the original did it:

- `volatile` to hold an order. It is right for hardware registers and for flags that an interrupt changes.
- Statements without effect, `+ 0`, unused variables, tests written twice.
- A second name for a value, only to move a register.
- Extra arguments or wrong prototypes that only fill a register.
- `#pragma` lines that switch off parts of the optimiser. Nearly every function that seemed to need one had a different cause, most often section 13 or an object of the wrong size. What turned out to be real is the option `-ipa file`, see [COMPILER.md](COMPILER.md#data), and `optimize_for_size` in one library file.
- Inline assembly, except where the original was assembly as well.

**Bugs of the original stay in.** If the ROM really reads a variable that was never set, the C does the same.
