/* arm9 0x0203E12C-0x020498A0: the scripts of the maps, 462 functions (merge of src\arm9\func_<ADDR>.c).
 * A script is a list of halfwords: the number of a command and its arguments. Up to 32 threads run at the same time; the
 * task 0203E238 calls the commands of each one through the table 0211DAE4 (385 entries) until a command lets it wait.
 *   .rodata 0x02118108-0x0211811C  .data 0x0211DA6C-0x0211E0E8  .bss 0x0214AFF8-0x0214C308, filler to 0x0214C320
 * Needs -ipa file: the .bss is one list sorted by size, and the ROM reaches its small variables from the address of its start. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_game_i.h"
#include "shared/arm9_game_j.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_lib_h.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/globals_h.h"
#include "shared/globals_j.h"
#include "shared/heap.h"
#include "shared/overlays.h"
#include "shared/overlays_h.h"
#include "shared/overlays_j.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"
#include "shared/ov00.h"
#include "shared/ov06.h"
#include "shared/ov13.h"
#include "shared/ov14.h"

/* ---- types ---- */

/* A value moving along a parabola: 0202BDEC fills it, 0202BEE8 goes one step */
typedef struct ScriptPath {
    s16 step;               /* 0x00: -1 = none */
    s16 steps;
    s32 unk4[6];
    s16 x;                  /* 0x1c */
    s16 y;
    s16 x0;                 /* 0x20 */
    s16 y0;
} ScriptPath;

/* One running script (0x88 bytes) */
typedef struct ScriptThread {
    /* 0x00: 1 = in use, 4 = waits, 8 = path, 0x20 / 0x40 = the sprite of the main / sub screen belongs to the parent,
       0x80 = goes on with the next command, 0x100 = keeps its place on the map, 0x200 = follows a character */
    u16 flags;
    u16 index;              /* 0x02 */
    u8 parent;              /* 0x04: 0xff = none */
    u8 children[16];        /* 0x05: 0xff = none */
    u16 *pc;                /* 0x18 */
    u16 random;             /* 0x1c */
    s16 wait;               /* 0x1e: frames, below 0 = for ever */
    u16 sprite;             /* 0x20: main screen, 0xffff = none */
    u16 sprite2;            /* 0x22: sub screen */
    ScriptPath path;        /* 0x24 */
    u8 unk48[4];
    u16 *stack[4];          /* 0x4c: the newest first */
    s16 regs[8];            /* 0x5c */
    u8 bits[4];             /* 0x6c: bit array */
    u16 image[4];           /* 0x70: 0xffff = none */
    s8 unk78[4];            /* 0x78 */
    s8 unk7C[4];            /* 0x7c */
    u16 target;             /* 0x80: number of the character it follows */
    s16 dx;                 /* 0x82 */
    s16 dy;                 /* 0x84 */
} ScriptThread;

typedef void (*ScriptCommand)(ScriptThread *t);

/* The task that runs them, 0203E238 */
typedef struct ScriptTask {
    u8 unk0[0x1c];
    s32 state;              /* 0x1c: 300 = runs, 500 = stopped */
    u16 unk20;
    u16 unk22;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s16 unk30;
    s32 unk34;
    s16 unk38;
    u16 text[17];           /* 0x3a */
    u16 unk5C;
} ScriptTask;

/* Map character (record of 0x130 bytes, arm9_0206018c) and sprite (0x58 bytes, arm9_0207a7a0), the fields read here */
typedef struct MapChar {
    Split32 x;              /* 0x00 */
    Split32 y;              /* 0x04 */
    u8 unk8[0x1c];
    u32 flags;              /* 0x24 */
    u8 unk28[0x52];
    s16 dir;                /* 0x7a */
    u8 unk7C[8];
    u16 priority;           /* 0x84 */
    u8 unk86[0x46];
    u16 priority2;          /* 0xcc */
    u8 unkCE[0x62];
} MapChar;

typedef struct MapSprite {
    Split32 x;              /* 0x00 */
    Split32 y;              /* 0x04 */
    u8 unk8[0x2c];
    s16 unk34;
    s16 unk36;
    u8 unk38[0x20];
} MapSprite;

/* Tasks 0203E9DC and 0203EA9C: the picture gets darker or brighter; then the thread that waits goes on */
typedef struct FadeTask {
    u8 unk0[0x1c];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    u8 unk24[0x44];
    s16 level;              /* 0x68 */
    s16 goal;               /* 0x6a */
    s16 step;               /* 0x6c */
    u8 thread;              /* 0x6e: 0xff = none */
} FadeTask;

/* Small tasks that let the thread go on after some frames or when a message is over */
typedef struct WaitTask {
    u8 unk0[0x1c];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    s16 thread;             /* 0x24 */
    s16 time;               /* 0x26 */
    s16 sprite;             /* 0x28 */
    s16 kind;               /* 0x2a: 0x100 = the thread does not wait */
} WaitTask;

/* Task of the message box (0x44 bytes, arm9_0204e458, which has it in its own file), and a window of the same file */
typedef struct MessageBox {
    u8 unk0[0x1c];
    s32 state;              /* 0x1c: 10000 = ends */
    s32 timer;              /* 0x20 */
    s8 graphic;             /* 0x24 */
    u8 window;              /* 0x25 */
    u16 id;                 /* 0x26 */
    u16 number;             /* 0x28 */
    u16 unk2A;
    u16 unk2C;
    u16 mode;               /* 0x2e */
    u16 sprite0;            /* 0x30: the arrow, 0xffff = none */
    u16 sprite1;            /* 0x32: frame of the name */
    u16 sprite2;            /* 0x34: face */
    u16 unk36;
    s32 text;               /* 0x38: name, 0 = none */
    s32 mosaicH;            /* 0x3c */
    s32 mosaicV;            /* 0x40 */
} MessageBox;

typedef struct MessageWindow {
    u16 flags;              /* 0x00: 1 = sub screen */
    u8 unk2[0xc];
    s16 x;                  /* 0x0e: tiles */
    s16 y;                  /* 0x10 */
} MessageWindow;

/* Result of 0205093C and 02050A04 */
typedef struct BoxPlace {
    s16 x;                  /* tiles */
    s16 y;
    s16 targetX;            /* pixels, who speaks */
    s16 targetY;
} BoxPlace;

/* Tasks 02042F88 and 020430F0: one text in a message box that is open */
typedef struct SpeechTask {
    u8 unk0[0x1c];
    s32 state;              /* 0x1c: 300 = text runs, 10000 = ends */
    s32 wait;               /* 0x20 */
    u16 color;              /* 0x24 */
    u16 number;             /* 0x26: file * 100 + text */
    u16 name;               /* 0x28: 0xffff = none */
    u16 face;               /* 0x2a: 0xffff = none */
    u8 unk2C[4];
    u16 mode;               /* 0x30 */
    u8 window;              /* 0x32 */
    u8 unk33;
    s32 text;               /* 0x34 */
    u16 thread;             /* 0x38 */
    u8 unk3A[0x2a];
    u16 id;                 /* 0x64 */
} SpeechTask;

/* Tasks 02044A68 and 02044C9C: a question with two or three answers */
typedef struct QuestionTask {
    u8 unk0[0x10];
    void (*onEnd)(void);    /* 0x10 */
    u8 unk14[8];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    u16 unk24;
    s16 number[3];          /* 0x26: file * 100 + text, -1 = none; 02044A68 has two and the first argument of 0202D01C */
    u16 kind;               /* 0x2c: first argument of 0202D068; 02044868 stores the number of the thread here */
    u8 unk2E[0x3a];
    u8 thread;              /* 0x68 */
    u16 *text[3];           /* 0x6c */
} QuestionTask;

/* Tasks of the menus that a script opens (020CB790 and others): they let the thread go on when they end */
typedef struct MenuTask {
    u8 unk0[0x1c];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    u8 unk24[0x40];
    u8 thread;              /* 0x64 */
} MenuTask;

/* Task 02046280: a value from 0 to 100 goes up or down */
typedef struct LevelTask {
    u8 unk0[0x68];
    u16 bit;                /* 0x68: 1 = main screen, 2 = sub screen */
    u16 screens;            /* 0x6a */
    s16 step;               /* 0x6c */
    s16 level;              /* 0x6e */
    void (*set)(s16 screens, s16 level); /* 0x70 */
} LevelTask;

/* Record of a quest (0x44 bytes, ov00_021fa900, which has it whole in its own file), the fields read here */
struct Quest {
    s16 unk0;
    s8 unk2;
    s8 unk3;                /* 0x03: -1 = none */
    u8 unk4[0x24];
    s16 flag28;             /* 0x28: numbers of flags, one per step of the quest */
    s16 flag2A;             /* 0x2a */
    s16 flag2C;             /* 0x2c */
    s16 flag2E;             /* 0x2e */
    s16 flag30;             /* 0x30 */
    s16 unk32;
    u8 unk34[0x10];
};

/* Task 020468B8: a question in the notice window */
typedef struct NoticeTask {
    u8 unk0[0x1c];
    s32 state;              /* 0x1c */
    u8 unk20[0x48];
    s16 unk68;              /* first two arguments of 0202C1A8 */
    s16 unk6A;
    u16 kind;               /* 0x6c */
    s16 thread;             /* 0x6e */
} NoticeTask;

/* Tasks 02046D28, 02047A04 and 020495D8: the map ends, a menu runs, the map comes back */
typedef struct SceneTask {
    u8 unk0[0x1c];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    u8 unk24[0x44];
    s16 kind;               /* 0x68 */
} SceneTask;

/* Tasks 02047168, 02047180, 02047484 and 020474A4: a window at the lower edge comes or goes */
typedef struct SlideTask {
    u8 unk0[0x1c];
    s32 state;              /* 0x1c */
    u8 unk20[0x48];
    u8 thread;              /* 0x68 */
} SlideTask;

/* Tasks 0204810C, 02048300, 0204865C and 0204882C: a background image comes or goes */
typedef struct ImageTask {
    u8 unk0[0x1c];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    u8 unk24[0x44];
    u8 thread;              /* 0x68 */
    u8 unk69[3];
    s16 bg;                 /* 0x6c */
    u16 image;              /* 0x6e */
    s16 palette;            /* 0x70 */
    s16 paletteCount;       /* 0x72 */
    s32 fade;               /* 0x74: number of the color fade */
} ImageTask;

/* Task 020490E4: another scene runs, then the scripts go on */
typedef struct StageTask {
    u8 unk0[0x1c];
    s32 state;              /* 0x1c */
    s32 wait;               /* 0x20 */
    u8 unk24[0x44];
    s16 kind;               /* 0x68 */
    u8 thread;              /* 0x6a */
} StageTask;

/* Row of the table of places (8 bytes, enctbl.bin, 020CE7EC) */
typedef struct PlaceData {
    u16 unk0;               /* 0xffff = none */
    u16 unk2;
    u16 unk4;               /* from 1 */
    s16 unk6;
} PlaceData;

/* The files of one background, and the order to load it: the types of arm9_020497b0, which has them in its own file */
typedef struct BgGraphics {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    void *palette;          /* 0x0c */
    void *chars;            /* 0x10 */
    void *screen;           /* 0x14 */
} BgGraphics;

typedef struct BgLoad {
    u8 bg;                  /* 0x00 */
    s16 firstTile;          /* 0x02 */
    s8 palette;             /* 0x04 */
    s8 paletteCount;        /* 0x05 */
    s16 x;                  /* 0x06 */
    s16 y;                  /* 0x08 */
    s16 w;                  /* 0x0a */
    s16 h;                  /* 0x0c */
    s16 srcX;               /* 0x0e */
    s16 srcY;               /* 0x10 */
    void *colors;           /* 0x14 */
    void *chars;            /* 0x18 */
    void *screen;           /* 0x1c */
} BgLoad;

extern MapChar D_02176A10[0x30]; /* owner arm9_0206018c: the characters of the main screen; its type has more fields */

/* ---- own data ---- */

/* First text of each kind of Digimon (DigimonData.unk1D) when it speaks; the scripts give the number of kind 6 */
u16 D_0211DA6C[8] = { 5026, 5525, 6024, 6523, 7022, 7521, 8019, 8518 };
extern ScriptCommand D_0211DAE4[385]; /* at the end of the file */

/* The compiler sorts them by size; the order of definition of equal sizes is ONE that gives the places of the ROM
 * (UNDECIDABLE which one the original had) */
s8 D_0214AFFC;              /* sub screen: number of the graphics of the window, -1 = none */
s8 D_0214AFFA;              /* sub screen: number of the picture, -1 = none */
s8 D_0214AFF9;              /* main screen: number of the window, -1 = none */
u8 D_0214AFFD;
s8 D_0214AFFF;              /* main screen: number of the picture */
s8 D_0214AFFE;              /* sub screen: number of the window */
s8 D_0214AFF8;              /* main screen: number of the graphics of the window */
u8 D_0214AFFB;
s16 D_0214B002;             /* music that comes back, -1 = none */
u16 D_0214B000;             /* tasks 02046280 that run, bits */
u16 D_0214B004;             /* state of the message boxes, bits */
u32 D_0214B00C;             /* id of the task 0203E238 */
s32 *D_0214B014;            /* the script file */
s32 D_0214B008;
s32 D_0214B010;
s32 D_0214B018[4];
s32 D_0214B028[8];
s32 D_0214B0C8[0x20];       /* script of each place of the main screen */
s16 D_0214B048[0x40];       /* variables of all scripts, numbers 0x8009 to 0x8048 */
s32 D_0214B148[0x30];      /* script of each character of the main screen */
ScriptThread D_0214B208[32];

/* Place in the script file. An addition of numbers: the ROM has the offset as its first operand (0203E5C8 +8), an address plus
   an offset would have the address first */
#define SCRIPT_AT(offset) ((u16 *)((offset) + (s32)D_0214B014))

/* ---- functions ---- */

void func_arm9_0203E238(void);
void *func_arm9_0203E4F4(void);
s32 func_arm9_0203E5E0(s32 script, s32 i);
u8 func_arm9_0203E6CC(u16 *pc, s32 i);
void func_arm9_0203E960(u8 i, s16 wait);
void func_arm9_0203E9DC(void);
void func_arm9_0203EA9C(void);
void func_arm9_0203EBC4(u8 i);
void func_arm9_0203EF9C(ScriptThread *t);
void func_arm9_020421BC(void);
void func_arm9_02042368(void);
void func_arm9_020423D8(void);
void func_arm9_02042660(s16 a, s16 b);
void func_arm9_020426C8(s16 a, s16 b);
void func_arm9_020427B0(s16 a, s16 b);
void func_arm9_02042818(s16 a, s16 b);
void func_arm9_02042CA8(ScriptThread *t, s32 number);
void func_arm9_02042D60(void);
void func_arm9_02042D98(void);
void func_arm9_02042EB0(void);
void func_arm9_02042F18(void);
void func_arm9_02042F88(void);
void func_arm9_020430F0(void);
void func_arm9_02043294(SpeechTask *o);
void func_arm9_020433D8(SpeechTask *o);
void func_arm9_0204351C(SpeechTask *o);
void func_arm9_020435CC(SpeechTask *o);
void func_arm9_0204367C(SpeechTask *o);
void func_arm9_02043798(SpeechTask *o);
u16 *func_arm9_020438B4(s32 i);
void func_arm9_02044514(ScriptThread *t);
void func_arm9_02044A68(void);
void func_arm9_02044B50(void);
void func_arm9_02044C9C(void);
void func_arm9_02044E64(void);
void func_arm9_020450BC(void);
void func_arm9_02045310(void);
void func_arm9_02045A94(void);
void func_arm9_02046280(void);
void func_arm9_02046680(ScriptThread *t);
void func_arm9_020468B8(void);
void func_arm9_02046D28(void);
void func_arm9_02047168(void);
void func_arm9_02047180(void);
void func_arm9_02047198(SlideTask *o, s8 *window);
void func_arm9_02047484(void);
void func_arm9_020474A4(void);
void func_arm9_020474C4(SlideTask *o, s8 *window, s8 *graphic);
void func_arm9_020479AC(ScriptThread *t, s32 script);
void func_arm9_02047A04(void);
void func_arm9_0204810C(void);
void func_arm9_02048300(void);
void func_arm9_0204865C(void);
void func_arm9_0204882C(void);
void func_arm9_020490E4(void);
void func_arm9_020495D8(void);
void func_arm9_02049774(ScriptThread *t, s32 script);
s16 func_arm9_020497B0(ScriptThread *t, s16 v);
s16 func_arm9_02049800(ScriptThread *t);
s32 func_arm9_02049864(ScriptThread *t, s32 i);
s32 func_arm9_02049880(ScriptThread *t);

/* 0x0203E12C */
void func_arm9_0203E12C(void)
{
    ScriptTask *o;
    s32 i;

    D_0214B014 = D_02227E20;
    o = sub_02082320(func_arm9_0203E238, 0x126);
    D_0214B00C = sub_020824b8(o);
    o->state = 0;
    o->unk20 = 0;
    o->unk22 = 0;
    o->unk38 = -1;
    o->unk5C = 0xffff;
    o->unk24 = 0;
    o->unk28 = 0;
    o->unk2C = 0;
    o->unk30 = 0;
    o->unk34 = 0;
    for (i = 0; i < 0x20; i++) {
        D_0214B208[i].flags = 0;
    }
    D_0214B002 = -1;
    D_0214B004 = 0;
    for (i = 0; i < 4; i++) {
        D_0214B018[i] = 0;
    }
    D_0214B008 = 0;
    D_0214B010 = 0;
    for (i = 0; i < 8; i++) {
        D_0214B028[i] = 0;
    }
    D_0214AFF8 = -1;
    D_0214AFFC = -1;
    D_0214AFF9 = -1;
    D_0214AFFE = -1;
    D_0214AFFF = -1;
    D_0214AFFA = -1;
    D_0214B000 = 0;
}

/* 0x0203E238. ROM bug: x and y are used without a value when the sprite of the thread does not exist any more */
void func_arm9_0203E238(void)
{
    ScriptTask *o;
    Split32 scrollX[2];
    Split32 scrollY[2];
    s32 i;
    s16 x;
    s16 y;
    ScriptThread *t;
    s32 screen;
    MapChar *c;
    MapSprite *s;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        o->state = 300;
        break;
    case 300:
        break;
    case 500:
    default:
        return;
    }
    sub_0207ed64(&scrollX[0], &scrollY[0], 0, 0);
    sub_0207edac(&scrollX[1], &scrollY[1], 0, 0);
    t = D_0214B208;
    for (i = 0; i < 32; i++, t++) {
        if (o->state != 300) {
            return;
        }
        if (t->flags & 1) {
            if (t->sprite != 0xffff) {
                screen = 0;
            } else {
                screen = (t->sprite2 != 0xffff) ? 1 : -1;
            }
            if (screen != -1) {
                if (t->flags & 8) {
                    if (sub_0202bee8(&t->path) == 0) {
                        t->path.step = -1;
                        t->flags &= ~0xc;
                    }
                    x = t->path.x;
                    y = t->path.y;
                } else if (t->flags & 0x100) {
                    x = t->dx - scrollX[screen].h.hi;
                    y = t->dy - scrollY[screen].h.hi;
                } else if (t->flags & 0x200) {
                    if (screen != 0) {
                        c = sub_02062370(t->target);
                    } else {
                        c = sub_02062338(t->target);
                    }
                    if (c == 0) {
                        func_arm9_02044514(t);
                        screen = -1;
                    } else {
                        x = c->x.h.hi + t->dx - scrollX[screen].h.hi;
                        y = c->y.h.hi + t->dy - scrollY[screen].h.hi;
                    }
                } else {
                    if (screen != 0) {
                        s = sub_0207c338(t->sprite2);
                    } else {
                        s = sub_0207c2f4(t->sprite);
                    }
                    if (s != 0) {
                        x = s->x.h.hi;
                        y = s->y.h.hi;
                    }
                }
                if (screen == 0) {
                    sub_0207c37c(t->sprite, (u16)x, (u16)y);
                } else if (screen == 1) {
                    sub_0207c3c8(t->sprite2, (u16)x, (u16)y);
                }
            }
            if ((t->flags & 4) == 0) {
                t->flags |= 0x80;
                while (t->flags & 0x80) {
                    D_0211DAE4[*t->pc++](t);
                }
            } else if (t->wait > 0) {
                t->wait--;
                if (t->wait < 1) {
                    t->flags &= ~4;
                }
            }
        }
    }
}

/* 0x0203E4F4 */
void *func_arm9_0203E4F4(void)
{
    return sub_02082478(D_0214B00C);
}

/* 0x0203E50C */
void func_arm9_0203E50C(void)
{
    sub_0202a610(1);
    sub_0202a610(0x13);
    sub_0202a610(3);
    sub_0202a610(0xf);
}

/* 0x0203E534 */
void func_arm9_0203E534(void)
{
    ScriptTask *o = func_arm9_0203E4F4();
    o->state = 500;
}

/* 0x0203E548 */
void func_arm9_0203E548(void)
{
    ScriptTask *o = func_arm9_0203E4F4();
    if (o == 0) {
        return;
    }
    if (o->state != 500) {
        return;
    }
    sub_0202a610(0x13);
    o->state = 300;
}

/* 0x0203E578 */
u8 func_arm9_0203E578(s32 script)
{
    return func_arm9_0203E5E0(script, 0);
}

/* 0x0203E58C */
s32 func_arm9_0203E58C(s32 v)
{
    s32 i = 0;
    s32 *file = D_0214B014;
    for (;;) {
        if (v == file[i]) {
            break;
        }
        i++;
    }
    return i;
}

/* 0x0203E5B4 */
s32 func_arm9_0203E5B4(s32 i)
{
    s32 *file = D_0214B014;
    return file[i];
}

/* 0x0203E5C8 */
void func_arm9_0203E5C8(void *p, s32 script)
{
    ScriptThread *t = p;
    t->pc = SCRIPT_AT(script);
}

/* 0x0203E5E0. Returns s32: the ROM cuts the result to u8 here (+dc) and again in 0203E578 (+c) */
s32 func_arm9_0203E5E0(s32 script, s32 i)
{
    ScriptThread *t;
    s32 k;
    s32 *file;

    for (; i < 0x20; i++) {
        if (D_0214B208[i].flags == 0) {
            break;
        }
    }
    D_0214B208[i].flags = 1;
    t = &D_0214B208[i];
    file = D_0214B014;
    t->index = i;
    t->pc = (u16 *)((u8 *)file + (file[script] & ~1));
    t->random = 0;
    t->wait = 0;
    t->sprite = 0xffff;
    t->sprite2 = 0xffff;
    t->parent = 0xff;
    for (k = 0; k < 16; k++) {
        t->children[k] = 0xff;
    }
    t->path.step = -1;
    for (k = 0; k < 8; k++) {
        t->regs[k] = 0;
    }
    for (k = 0; k < 4; k++) {
        t->bits[k] = 0;
    }
    return (u8)i;
}

/* 0x0203E6CC */
u8 func_arm9_0203E6CC(u16 *pc, s32 i)
{
    ScriptThread *t;
    s32 k;

    for (; i < 0x20; i++) {
        if (D_0214B208[i].flags == 0) {
            break;
        }
    }
    D_0214B208[i].flags = 1;
    t = &D_0214B208[i];
    t->index = i;
    t->pc = pc;
    t->random = 0;
    t->wait = 0;
    t->sprite = 0xffff;
    t->sprite2 = 0xffff;
    t->parent = 0xff;
    for (k = 0; k < 16; k++) {
        t->children[k] = 0xff;
    }
    t->image[0] = 0xffff;
    t->image[1] = 0xffff;
    t->image[2] = 0xffff;
    t->image[3] = 0xffff;
    t->path.step = -1;
    for (k = 0; k < 8; k++) {
        t->regs[k] = 0;
    }
    for (k = 0; k < 4; k++) {
        t->bits[k] = 0;
    }
    return (u8)i;
}

/* 0x0203E7B4 */
ScriptThread *func_arm9_0203E7B4(u32 i)
{
    if (i < 0x10) {
        return &D_0214B208[i];
    }
    return 0;
}

/* 0x0203E7D4 */
void func_arm9_0203E7D4(u8 id)
{
    ScriptThread *t;
    s32 i;
    u8 parent;

    if (id >= 0x20) {
        return;
    }
    t = &D_0214B208[id];
    if (t->flags == 0) {
        return;
    }
    for (i = 0; i < 0x10; i++) {
        if (t->children[i] != 0xff) {
            func_arm9_0203E7D4(t->children[i]);
        }
    }
    parent = t->parent;
    if (parent != 0xff) {
        if ((t->flags & 0x20) == 0 && t->sprite != 0xffff) {
            sub_0207ac54(t->sprite);
        }
        if ((t->flags & 0x40) == 0 && t->sprite2 != 0xffff) {
            sub_0207ad14(t->sprite2);
        }
        i = 0;
        while (1) {
            if (id == D_0214B208[parent].children[i]) {
                break;
            }
            i++;
        }
        D_0214B208[parent].children[i] = 0xff;
    } else {
        if (t->sprite != 0xffff) {
            sub_0207ac54(t->sprite);
        }
        if (t->sprite2 != 0xffff) {
            sub_0207ad14(t->sprite2);
        }
    }
    t->flags = 0;
}

/* 0x0203E8EC */
void func_arm9_0203E8EC(s32 i, s16 v)
{
    D_0214B048[i + 0x7ff7] = v;
}

/* 0x0203E908 */
s32 func_arm9_0203E908(s32 i)
{
    return D_0214B048[i + 0x7ff7];
}

/* 0x0203E924 */
s16 func_arm9_0203E924(u8 i)
{
    return D_0214B208[i].flags != 0;
}

/* 0x0203E950 */
void func_arm9_0203E950(u8 i)
{
    func_arm9_0203E960(i, -1);
}

/* 0x0203E960 */
void func_arm9_0203E960(u8 i, s16 wait)
{
    ScriptThread *t = &D_0214B208[i];
    u32 flags = t->flags;
    if (flags == 0) {
        return;
    }
    if (wait == 0) {
        flags = flags & ~4;
    } else {
        flags = flags | 4;
    }
    t->flags = flags;
    t->wait = wait;
}

/* 0x0203E998 */
void func_arm9_0203E998(void)
{
    FadeTask *o = sub_02082320(func_arm9_0203EA9C, 0xf000);
    o->state = 0;
    o->wait = 0;
    o->step = -4;
    o->level = 0;
    o->goal = o->step << 2;
    o->thread = 0xff;
}

/* 0x0203E9DC */
void func_arm9_0203E9DC(void)
{
    FadeTask *o = sub_0208245c();

    switch (o->state) {
    case 0:
        func_ov00_022035F0();
        o->state = 300;
        break;
    case 300:
        o->level = o->level + o->step;
        sub_0204c8ac(0, 0x90, o->level);
        sub_0204c8ac(0x900, 0x100, o->level);
        sub_0204c8ac(0xa00, 0x800, o->level);
        sub_0204c1fc();
        if (o->level == o->goal) {
            o->state = 10000;
        }
        break;
    case 10000:
        func_ov00_022033B0();
        if (o->thread != 0xff) {
            func_arm9_0203EBC4(o->thread);
        }
        sub_020823d8(o);
        break;
    }
}

/* 0x0203EA9C */
void func_arm9_0203EA9C(void)
{
    FadeTask *o = sub_0208245c();

    switch (o->state) {
    case 0:
        func_ov00_02203628();
        o->state = 300;
        break;
    case 300:
        o->level = o->level + o->step;
        sub_0204c98c(0, 0x90, o->level);
        sub_0204c98c(0x900, 0x100, o->level);
        sub_0204c98c(0xa00, 0x800, o->level);
        sub_0204c214();
        if (o->level == o->goal) {
            o->state = 10000;
        }
        break;
    case 10000:
        func_ov00_022034D0();
        if (o->thread != 0xff) {
            func_arm9_0203EBC4(o->thread);
        }
        sub_020823d8(o);
        break;
    }
}

/* 0x0203EB5C */
void func_arm9_0203EB5C(void)
{
    FadeTask *o = sub_02082320(func_arm9_0203EA9C, 0xf000);
    o->state = 0;
    o->wait = 0;
    o->step = 4;
    o->level = -(o->step << 2);
    o->goal = 0;
    o->thread = 0xff;
}

/* 0x0203EBA0 */
s32 func_arm9_0203EBA0(void)
{
    return func_arm9_0203E908(-0x7fd9);
}

/* 0x0203EBB4 */
s32 func_arm9_0203EBB4(void)
{
    return sub_0204cf78(-1);
}

/* 0x0203EBC4 */
void func_arm9_0203EBC4(u8 i)
{
    ScriptThread *t = &D_0214B208[i];
    if (t->flags == 0) {
        return;
    }
    t->flags &= ~4;
    t->wait = 0;
}

/* 0x0203EBF8 */
void func_arm9_0203EBF8(s32 i, s32 n, s16 v)
{
    ScriptThread *t = func_arm9_0203E7B4(i);
    t->regs[n] = v;
}

/* 0x0203EC14 */
void func_arm9_0203EC14(s32 i, u16 v)
{
    ScriptThread *t = func_arm9_0203E7B4(i);
    t->sprite2 = v;
}

/* 0x0203EC28 */
void func_arm9_0203EC28(u16 v)
{
    ScriptTask *o;

    if (v > 0x120) {
        return;
    }
    o = func_arm9_0203E4F4();
    o->unk5C = v;
    sub_0202ea00(0xc4c);
}

/* 0x0203EC50: the task goes on with the next thread */
void func_arm9_0203EC50(ScriptThread *t)
{
    t->flags = t->flags & ~0x80;
}

/* 0x0203EC60 */
void func_arm9_0203EC60(ScriptThread *t)
{
    u16 *pc = t->pc;
    t->pc = pc - *pc;
    func_arm9_0203EC50(t);
}

/* 0x0203EC7C */
void func_arm9_0203EC7C(ScriptThread *t)
{
    u16 *pc = t->pc;
    t->pc = pc + *pc;
    func_arm9_0203EC50(t);
}

/* 0x0203EC98 */
void func_arm9_0203EC98(ScriptThread *t)
{
    s32 a = func_arm9_020497B0(t, (s16)t->pc[1]);
    s32 b = func_arm9_020497B0(t, (s16)t->pc[2]);
    if (b == t->regs[a]) {
        t->pc += t->pc[0];
        func_arm9_0203EC50(t);
        return;
    }
    t->pc += 3;
}

/* 0x0203ECF8 */
void func_arm9_0203ECF8(ScriptThread *t)
{
    if (sub_0202eafc(func_arm9_020497B0(t, (s16)t->pc[1])) != 0) {
        t->pc += t->pc[0];
        func_arm9_0203EC50(t);
        return;
    }
    t->pc += 2;
}

/* 0x0203ED40 */
void func_arm9_0203ED40(ScriptThread *t)
{
    t->pc += t->pc[0];
}

/* 0x0203ED54 */
void func_arm9_0203ED54(ScriptThread *t)
{
    func_arm9_02049774(t, func_arm9_02049880(t));
}

/* 0x0203ED70 */
void func_arm9_0203ED70(ScriptThread *t)
{
    s32 i;
    t->pc = t->stack[0];
    for (i = 0; i < 3; i++) {
        t->stack[i] = t->stack[i + 1];
    }
}

/* 0x0203ED98 */
void func_arm9_0203ED98(ScriptThread *t)
{
    s32 script = func_arm9_02049880(t);
    t->pc = SCRIPT_AT(script);
}

/* 0x0203EDBC */
void func_arm9_0203EDBC(ScriptThread *t)
{
    s32 i = func_arm9_02049800(t);
    s32 script = func_arm9_02049880(t);
    ScriptThread *other = func_arm9_0203E7B4((u8)i);
    other->pc = SCRIPT_AT(script);
}

/* 0x0203EDF8 */
void func_arm9_0203EDF8(ScriptThread *t)
{
    s16 wait = func_arm9_02049800(t);
    func_arm9_0203E960(t->index, wait);
    func_arm9_0203EC50(t);
}

/* 0x0203EE20 */
void func_arm9_0203EE20(ScriptThread *t)
{
    u16 n = func_arm9_02049800(t);
    t->random = sub_02082090(n);
}

/* 0x0203EE40 */
void func_arm9_0203EE40(ScriptThread *t)
{
    u16 n = func_arm9_02049800(t);
    s32 i = func_arm9_02049800(t);
    t->regs[i] = sub_02082090(n);
}

/* 0x0203EE74 */
void func_arm9_0203EE74(ScriptThread *t)
{
    sub_0202ea00(func_arm9_02049800(t));
}

/* 0x0203EE84 */
void func_arm9_0203EE84(ScriptThread *t)
{
    sub_0202ea98(func_arm9_02049800(t));
}

/* 0x0203EE94 */
void func_arm9_0203EE94(ScriptThread *t)
{
    sub_0202bd2c(t->pc[0], t->bits);
    t->pc += 1;
}

/* 0x0203EEBC */
void func_arm9_0203EEBC(ScriptThread *t)
{
    sub_0202bd68(t->pc[0], t->bits);
    t->pc += 1;
}

/* 0x0203EEE4 */
void func_arm9_0203EEE4(ScriptThread *t)
{
    u16 v = t->pc[1];
    u16 set = sub_0202eafc((s16)(v & 0x7fff));
    if (set == (u16)(v >> 15)) {
        t->pc += 2;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x0203EF38 */
void func_arm9_0203EF38(ScriptThread *t)
{
    s32 bit = func_arm9_020497B0(t, (s16)t->pc[1]);
    s32 set = sub_0202bdac(bit, t->bits);
    if (set == t->pc[2]) {
        t->pc += 3;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x0203EF74 */
void func_arm9_0203EF74(ScriptThread *t)
{
    s32 v = func_arm9_02049800(t);
    if (v == 9999) {
        sub_0204bf00();
        return;
    }
    sub_0204becc(v);
}

/* 0x0203EF9C */
/* ROM +10 rsb r0, r0, #0: the number is handed over although 0204BFC4 takes none (arm9_game_b.h) */
void func_arm9_0203EF9C(ScriptThread *t)
{
    s32 v = func_arm9_02049800(t);
    if (v < 0) {
        sub_0204bfc4(-v);
    } else {
        sub_0204bfa4(v);
    }
}

/* 0x0203EFC0 */
void func_arm9_0203EFC0(ScriptThread *t)
{
    s32 i = func_arm9_02049800(t);
    t->regs[i]++;
}

/* 0x0203EFE4 */
void func_arm9_0203EFE4(ScriptThread *t)
{
    s32 i = func_arm9_02049800(t);
    s32 v = func_arm9_02049800(t);
    t->regs[i] += v;
}

/* 0x0203F014 */
void func_arm9_0203F014(ScriptThread *t)
{
    s32 i = func_arm9_02049800(t);
    t->regs[i] = -t->regs[i];
}

/* 0x0203F034 */
void func_arm9_0203F034(ScriptThread *t)
{
    s32 i = func_arm9_02049800(t);
    s32 v = func_arm9_02049800(t);
    t->regs[i] = t->regs[i] - v;
}

/* 0x0203F060 */
void func_arm9_0203F060(ScriptThread *t)
{
    s32 i = func_arm9_02049800(t);
    t->regs[i]--;
}

/* 0x0203F084 */
void func_arm9_0203F084(ScriptThread *t)
{
    s32 i = func_arm9_02049800(t);
    t->regs[i] = func_arm9_02049800(t);
}

/* 0x0203F0A8 */
void func_arm9_0203F0A8(ScriptThread *t)
{
    s32 yes = 0;
    u16 *pc = t->pc;

    switch (pc[1] & 0xff00) {
    case 0x000:
        if ((s16)pc[2] == t->regs[pc[1] & 0xff]) yes = 1;
        break;
    case 0x100:
        if (t->regs[pc[1] & 0xff] < (s16)pc[2]) yes = 1;
        break;
    case 0x200:
        if (t->regs[pc[1] & 0xff] > (s16)pc[2]) yes = 1;
        break;
    case 0x300:
        if (t->regs[pc[1] & 0xff] <= (s16)pc[2]) yes = 1;
        break;
    case 0x400:
        if (t->regs[pc[1] & 0xff] >= (s16)pc[2]) yes = 1;
        break;
    case 0x500:
        if ((s16)pc[2] != t->regs[pc[1] & 0xff]) yes = 1;
        break;
    }
    if (yes == 1) {
        t->pc = t->pc + 3;
    } else {
        t->pc = t->pc + pc[0];
    }
}

/* 0x0203F1C8: are these buttons down? ROM bug: 0x2fff keeps the bit 0x2000 of the kind, so "exactly these" (0x8000) never
   holds with the kinds 0x2000 and 0x3000 */
void func_arm9_0203F1C8(ScriptThread *t)
{
    u32 hit = 0;
    u32 keys = sub_02080aac();
    u16 *pc = t->pc;
    s32 v = pc[1];

    if ((v & 0x8000) && keys != (v & 0x2fff)) {
        t->pc = pc + pc[0];
        return;
    }
    switch (v & 0x7000) {
    case 0x0000:
        if (v & sub_02080aac()) hit = 1;
        break;
    case 0x1000:
        if (v & sub_02080abc()) hit = 1;
        break;
    case 0x2000:
        if (v & sub_02080adc()) hit = 1;
        break;
    case 0x3000:
        if (v & sub_02080afc()) hit = 1;
        break;
    case 0x4000:
        if (v & sub_02080acc()) hit = 1;
        break;
    }
    if (hit == 1) {
        t->pc += 2;
        return;
    }
    t->pc += t->pc[0];
}

/* 0x0203F2C8 */
void func_arm9_0203F2C8(ScriptThread *t)
{
    if (t->path.step != -1) {
        t->pc -= 1;
    } else {
        func_arm9_0203E7D4(t->index);
    }
    func_arm9_0203EC50(t);
}

/* 0x0203F308 */
void func_arm9_0203F308(ScriptThread *t)
{
    if (t->path.step != -1) {
        t->pc -= 1;
    } else {
        s32 i = func_arm9_02049800(t);
        u8 *children = t->children;
        if (children[i] != 0xff) {
            func_arm9_0203E7D4(children[i]);
            children[i] = 0xff;
        }
    }
    func_arm9_0203EC50(t);
}

/* Scenes that a script can start: number of the overlay (18 = none), its function, and whether the scripts stop */
extern const s32 D_0211810C[4];
extern void (*D_0211DA7C[4])(void *thread);
extern const s8 D_02118108[4];

/* 0x0203F360 */
void func_arm9_0203F360(ScriptThread *t)
{
    s32 i = func_arm9_02049800(t);
    if (D_0211810C[i] != 0x12) {
        sub_0202a610(D_0211810C[i]);
    }
    D_0211DA7C[i](t);
    if (D_02118108[i] != 0) {
        func_arm9_0203E534();
        func_arm9_0203EC50(t);
    }
}

/* 0x0203F3C0 */
void func_arm9_0203F3C0(ScriptThread *t)
{
    func_ov00_02200C64();
}

/* 0x0203F3CC */
void func_arm9_0203F3CC(ScriptThread *t)
{
    func_02200C94();
}

/* 0x0203F3D8 */
void func_arm9_0203F3D8(ScriptThread *t)
{
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xe);
    sub_0204c114();
    sub_0204c158();
    sub_0204e82c(1, 0);
    sub_0204e848(1, 0);
    sub_0204c1cc();
    sub_0204c1e4();
    sub_0207ac0c();
    sub_0207ac30();
    func_arm9_0203EC50(t);
}

/* 0x0203F42C */
void func_arm9_0203F42C(ScriptThread *t)
{
    ScriptTask *o = func_arm9_0203E4F4();
    func_ov00_02203778(t);
    sub_0202eb48();
    sub_0202ea00(0xc1d);
    sub_0202ea00(0xc1f);
    sub_0202ea00(0xc2c);
    o->unk30 = 0;
    func_arm9_0203EC50(t);
}

/* 0x0203F480 */
void func_arm9_0203F480(ScriptThread *t)
{
    ScriptTask *o = func_arm9_0203E4F4();
    s32 r;

    switch (o->unk30) {
    case 0:
        sub_0207728c(t);
        o->unk30 = o->unk30 + 1;
        break;
    case 1:
        r = sub_020772f4();
        if (r != 0) {
            sub_0202eb48();
            if (r == 1) {
                if (sub_0202eafc(0x46) != 0) {
                    r = 2;
                }
                if (g_021357C8.unk230 != 1000) {
                    r = 2;
                }
            }
            switch (r) {
            case 1:
                sub_0202ea00(0xc3b);
                func_arm9_0203E8EC(-0x7fe0, 1);
                break;
            case 2:
                sub_0202ea98(0xc3b);
                func_arm9_0203E8EC(-0x7fe0, 0);
                break;
            case 3:
                sub_0202ea98(0xc3b);
                func_arm9_0203E8EC(-0x7fe0, -1);
                break;
            }
            sub_0202ea00(0xc1f);
            o->unk30 = 0;
            func_arm9_0203EC50(t);
            return;
        }
        break;
    }
    t->pc -= 1;
    func_arm9_0203EC50(t);
}

/* 0x0203F59C */
void func_arm9_0203F59C(ScriptThread *t)
{
    s32 i;
    MapChar *c = D_02176A10;
    for (i = 0; i < 0x30; i++, c++) {
        if ((c->flags & 0x100000) != 0 && D_0214B148[i] == 0) {
            sub_02061d5c(i);
        }
    }
    func_ov00_022037A4();
    sub_0202ea98(0xc21);
    sub_02034038();
}

/* 0x0203F5FC */
void func_arm9_0203F5FC(ScriptThread *t)
{
    func_ov00_022033B0();
}

/* 0x0203F608 */
void func_arm9_0203F608(ScriptThread *t)
{
    if (sub_0202eafc(0xc1d) == 0) {
        func_ov00_022034D0();
    }
}

/* 0x0203F628 */
void func_arm9_0203F628(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    s16 c = func_arm9_02049800(t);
    s16 d = func_arm9_02049800(t);
    u16 e = func_arm9_02049800(t);
    func_arm9_02049880(t);
    func_ov00_022046CC(i, a, b, c, d, e);
}

/* 0x0203F6A8 */
void func_arm9_0203F6A8(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    s16 c = func_arm9_02049800(t);
    s16 d = func_arm9_02049800(t);
    u16 e = func_arm9_02049800(t);
    s32 script = func_arm9_02049880(t);
    if (sub_0202eafc(0xc1d) == 0) {
        func_ov00_02204760(i, a, b, c, d, e);
    }
    D_0214B0C8[i] = script;
}

/* 0x0203F74C. Characters from 10000 on are the Digimon of the player */
void func_arm9_0203F74C(ScriptThread *t)
{
    u16 id;
    u16 dir;
    s32 flags;
    s16 x;
    s16 y;

    id = func_arm9_02049800(t);
    x = func_arm9_02049800(t);
    y = func_arm9_02049800(t);
    dir = func_arm9_02049800(t);
    flags = func_arm9_02049880(t);
    if (id >= 10000) {
        DigimonData *mon = sub_02032b4c(id - 10000);
        id = mon->species;
    }
    sub_02061aa8(sub_02060560(id, x, y, dir), flags);
}

/* 0x0203F7DC */
void func_arm9_0203F7DC(ScriptThread *t)
{
    u16 id;
    u16 dir;
    s32 flags;
    s16 x;
    s16 y;

    id = func_arm9_02049800(t);
    x = func_arm9_02049800(t);
    y = func_arm9_02049800(t);
    dir = func_arm9_02049800(t);
    flags = func_arm9_02049880(t);
    if (sub_0202eafc(0xc1d) == 0) {
        if (id >= 10000) {
            DigimonData *mon = sub_02032b4c(id - 10000);
            id = mon->species;
        }
        sub_02061b58(sub_02060a74(id, x, y, dir), flags);
    }
}

/* 0x0203F880 */
void func_arm9_0203F880(ScriptThread *t)
{
    u16 id;
    u16 dir;
    u16 i;
    s32 flags;
    s16 x;
    s16 y;

    id = func_arm9_02049800(t);
    x = func_arm9_02049800(t);
    y = func_arm9_02049800(t);
    dir = func_arm9_02049800(t);
    flags = func_arm9_02049880(t);
    i = func_arm9_02049800(t);
    if (id >= 10000) {
        DigimonData *mon = sub_02032b4c(id - 10000);
        id = sub_02030698(mon->species);
    }
    sub_02060f88(id, x, y, dir, i);
    sub_02061aa8(i, flags);
}

/* 0x0203F934 */
void func_arm9_0203F934(ScriptThread *t)
{
    u16 id;
    u16 dir;
    u16 i;
    s32 flags;
    s16 x;
    s16 y;

    id = func_arm9_02049800(t);
    x = func_arm9_02049800(t);
    y = func_arm9_02049800(t);
    dir = func_arm9_02049800(t);
    flags = func_arm9_02049880(t);
    i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    if (id >= 10000) {
        DigimonData *mon = sub_02032b4c(id - 10000);
        id = sub_02030698(mon->species);
    }
    sub_0206143c(id, x, y, dir, i);
    sub_02061b58(i, flags);
}

/* 0x0203F9F4 */
void func_arm9_0203F9F4(ScriptThread *t)
{
    u16 id;
    u16 dir;
    u16 i;
    s32 flags;
    s16 x;
    s16 y;

    id = func_arm9_02049800(t);
    x = func_arm9_02049800(t);
    y = func_arm9_02049800(t);
    dir = func_arm9_02049800(t);
    flags = func_arm9_02049880(t);
    i = func_arm9_02049800(t);
    func_arm9_02049880(t);
    if (id >= 10000) {
        DigimonData *mon = sub_02032b4c(id - 10000);
        id = sub_02030698(mon->species);
    }
    sub_02060f88(id, x, y, dir, i);
    sub_02061aa8(i, flags);
}

/* 0x0203FAA8 */
void func_arm9_0203FAA8(ScriptThread *t)
{
    u16 id;
    u16 dir;
    u16 i;
    s32 flags;
    s16 x;
    s16 y;
    s32 script;

    id = func_arm9_02049800(t);
    x = func_arm9_02049800(t);
    y = func_arm9_02049800(t);
    dir = func_arm9_02049800(t);
    flags = func_arm9_02049880(t);
    i = func_arm9_02049800(t);
    script = func_arm9_02049880(t);
    if (sub_0202eafc(0xc1d) == 0) {
        if (id >= 10000) {
            DigimonData *mon = sub_02032b4c(id - 10000);
            id = sub_02030698(mon->species);
        }
        sub_0206143c(id, x, y, dir, i);
        sub_02061b58(i, flags);
        if (script != 0) {
            sub_02061b58(i, 0x100000);
        }
    }
    D_0214B148[i] = script;
}

/* 0x0203FB9C */
void func_arm9_0203FB9C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02061ca8(i);
}

/* 0x0203FBB4 */
void func_arm9_0203FBB4(ScriptThread *t)
{
    u16 i;
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    i = func_arm9_02049800(t);
    sub_02061d5c(i);
}

/* 0x0203FBE8: runs the script of the place (0 to 99) or character (from 100) that the player has touched */
void func_arm9_0203FBE8(ScriptThread *t)
{
    s32 n;
    s32 *scripts;
    func_ov00_02204968();
    n = func_arm9_0203E908(-0x7ff5);
    if (n == -1) {
        return;
    }
    if (n < 100) {
        scripts = D_0214B0C8;
    } else {
        n -= 100;
        scripts = D_0214B148;
    }
    if (scripts[n] != 0) {
        func_arm9_02049774(t, scripts[n]);
    }
    func_arm9_0203E8EC(-0x7ff5, -1);
}

/* 0x0203FC48 */
void func_arm9_0203FC48(ScriptThread *t)
{
    func_ov00_0220498C();
}

/* 0x0203FC54 */
void func_arm9_0203FC54(ScriptThread *t)
{
    func_ov00_022049A0();
    sub_0203d524();
}

/* 0x0203FC64 */
void func_arm9_0203FC64(ScriptThread *t)
{
    s32 x;
    s32 y;
    u16 id;
    u16 dirs;
    u16 mask;
    void *c;

    x = func_arm9_02049800(t);
    y = func_arm9_02049800(t);
    id = func_arm9_0203E908(-0x7ff4);
    D_02217348 = id;
    if (x == -1 && y == -1) {
        s16 w = (D_022174D4[id].x1 - D_022174D4[id].x0) * 8;
        s16 h = (D_022174D4[id].y1 - D_022174D4[id].y0) * 8;
        x = (s16)(D_022174D4[id].x0 * 8 + w);
        y = (s16)(D_022174D4[id].y0 * 8 + h);
    }
    sub_02060f88(sub_020307b4(0), x, y, 0, 0);
    c = sub_02062338(0);
    dirs = 0;
    mask = D_022174D4[id].mask;
    if (mask & 1) {
        dirs |= 4;
    }
    if (mask & 4) {
        dirs |= 1;
    }
    if (mask & 2) {
        dirs |= 8;
    }
    if (mask & 8) {
        dirs |= 2;
    }
    if (dirs != 0) {
        sub_02062a64(c, dirs);
    }
    sub_02061aa8(0, 0x2110);
}

/* 0x0203FDC0 */
void func_arm9_0203FDC0(ScriptThread *t)
{
    s32 x;
    s32 y;
    u16 id;
    u16 dirs;
    u16 mask;
    void *c;

    x = func_arm9_02049800(t);
    y = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    id = func_arm9_0203E908(-0x7ff3);
    D_02217346 = id;
    if (x == -1 && y == -1) {
        s16 w = (D_02217394[id].x1 - D_02217394[id].x0) * 8;
        s16 h = (D_02217394[id].y1 - D_02217394[id].y0) * 8;
        x = (s16)(D_02217394[id].x0 * 8 + w);
        y = (s16)(D_02217394[id].y0 * 8 + h);
    }
    sub_0206143c(sub_020307b4(0), x, y, 0, 0);
    c = sub_02062370(0);
    dirs = 0;
    mask = D_02217394[id].mask;
    if (mask & 1) {
        dirs |= 4;
    }
    if (mask & 4) {
        dirs |= 1;
    }
    if (mask & 2) {
        dirs |= 8;
    }
    if (mask & 8) {
        dirs |= 2;
    }
    if (dirs != 0) {
        sub_02062a64(c, dirs);
    }
    sub_02061b58(0, 0x2110);
}

/* 0x0203FF34: the Digimon of the team line up behind the player */
void func_arm9_0203FF34(ScriptThread *t)
{
    MapChar *player = sub_020623a8(0x10);
    s32 dir = player->dir;
    DigimonData *mon;
    u32 id;

    id = sub_02032eac(0);
    if (id == 0) {
        return;
    }
    mon = sub_02032ae4(id);
    sub_02060f88(sub_02030698(mon->species), player->x.h.hi, player->y.h.hi - 1, 1, 1);
    sub_02061aa8(1, 0x120);
    sub_02062b9c(sub_02062338(1), dir);
    id = sub_02032eac(1);
    if (id == 0) {
        return;
    }
    mon = sub_02032ae4(id);
    sub_02060f88(sub_02030698(mon->species), player->x.h.hi, player->y.h.hi - 1, 2, 2);
    sub_02061aa8(2, 0x130);
    sub_02062b9c(sub_02062338(2), dir);
    id = sub_02032eac(2);
    if (id == 0) {
        return;
    }
    mon = sub_02032ae4(id);
    sub_02060f88(sub_02030698(mon->species), player->x.h.hi, player->y.h.hi - 1, 3, 3);
    sub_02061aa8(3, 0x2140);
    sub_02062b9c(sub_02062338(3), dir);
}

/* 0x02040054 */
void func_arm9_02040054(ScriptThread *t)
{
    MapChar *player;
    s32 dir;
    DigimonData *mon;
    u32 id;

    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    player = sub_020623f4(0x10);
    dir = player->dir;
    id = sub_02032eac(0);
    if (id == 0) {
        return;
    }
    mon = sub_02032ae4(id);
    sub_0206143c(sub_02030698(mon->species), player->x.h.hi, player->y.h.hi - 1, 1, 1);
    sub_02061b58(1, 0x120);
    sub_02062b9c(sub_02062370(1), dir);
    id = sub_02032eac(1);
    if (id == 0) {
        return;
    }
    mon = sub_02032ae4(id);
    sub_0206143c(sub_02030698(mon->species), player->x.h.hi, player->y.h.hi - 1, 2, 2);
    sub_02061b58(2, 0x130);
    sub_02062b9c(sub_02062370(2), dir);
    id = sub_02032eac(2);
    if (id == 0) {
        return;
    }
    mon = sub_02032ae4(id);
    sub_0206143c(sub_02030698(mon->species), player->x.h.hi, player->y.h.hi - 1, 3, 3);
    sub_02061b58(3, 0x2140);
    sub_02062b9c(sub_02062370(3), dir);
}

/* 0x02040188: puts them on the place of the player */
void func_arm9_02040188(ScriptThread *t)
{
    MapChar *player;
    MapChar *c;

    player = sub_020623a8(0x10);
    if (player == 0) {
        return;
    }
    if (sub_02032eac(0) == 0) {
        return;
    }
    c = sub_02062338(1);
    c->x.w = player->x.w;
    c->y.w = player->y.w;
    if (sub_02032eac(1) == 0) {
        return;
    }
    c = sub_02062338(2);
    c->x.w = player->x.w;
    c->y.w = player->y.w;
    if (sub_02032eac(2) == 0) {
        return;
    }
    c = sub_02062338(3);
    c->x.w = player->x.w;
    c->y.w = player->y.w;
}

/* 0x02040218 */
void func_arm9_02040218(ScriptThread *t)
{
    MapChar *player;
    MapChar *c;

    player = sub_020623f4(0x10);
    if (player == 0) {
        return;
    }
    if (sub_02032eac(0) == 0) {
        return;
    }
    c = sub_02062370(1);
    c->x.w = player->x.w;
    c->y.w = player->y.w;
    if (sub_02032eac(1) == 0) {
        return;
    }
    c = sub_02062370(2);
    c->x.w = player->x.w;
    c->y.w = player->y.w;
    if (sub_02032eac(2) == 0) {
        return;
    }
    c = sub_02062370(3);
    c->x.w = player->x.w;
    c->y.w = player->y.w;
}

/* 0x020402A8 */
void func_arm9_020402A8(ScriptThread *t)
{
    func_ov00_02203660();
    func_arm9_0203EC50(t);
}

/* 0x020402C0 */
void func_arm9_020402C0(ScriptThread *t)
{
    func_ov00_02203688();
    func_arm9_0203EC50(t);
}

/* 0x020402D8 */
void func_arm9_020402D8(ScriptThread *t)
{
    s32 script = func_arm9_02049880(t);
    u16 place = func_arm9_02049800(t);
    func_ov00_022036B0(script);
    func_arm9_020479AC(t, script);
    func_arm9_0203E8EC(-0x7ff3, place);
}

/* 0x02040324 */
void func_arm9_02040324(ScriptThread *t)
{
    u16 x = func_arm9_02049800(t);
    s32 w = func_arm9_02049800(t);
    s32 h = func_arm9_02049800(t);
    sub_020641b4(x, w, h);
}

/* 0x02040360 */
void func_arm9_02040360(ScriptThread *t)
{
    u16 x = func_arm9_02049800(t);
    s32 w = func_arm9_02049800(t);
    s32 h = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02064224(x, w, h);
}

/* 0x020403B4 */
void func_arm9_020403B4(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02064294(i);
}

/* 0x020403CC */
void func_arm9_020403CC(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_020642b0(i);
}

/* 0x020403FC */
void func_arm9_020403FC(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_020642cc(i);
}

/* 0x02040414 */
void func_arm9_02040414(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_020642e8(i);
}

/* 0x02040444 */
void func_arm9_02040444(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02064304(i);
}

/* 0x0204045C */
void func_arm9_0204045C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_0206431c(i);
}

/* 0x0204048C */
void func_arm9_0204048C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u8 mode = func_arm9_02049800(t);
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    s8 speed = func_arm9_02049800(t);
    sub_02064800(i, mode, x, y, speed);
}

/* 0x020404F8 */
void func_arm9_020404F8(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u8 mode = func_arm9_02049800(t);
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    s8 speed = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_0206486c(i, mode, x, y, speed);
}

/* 0x0204057C */
void func_arm9_0204057C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u8 mode = func_arm9_02049800(t);
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    s8 speed = func_arm9_02049800(t);
    sub_020648d8(i, mode, x, y, speed);
}

/* 0x020405E8 */
void func_arm9_020405E8(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u8 mode = func_arm9_02049800(t);
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    s8 speed = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02064960(i, mode, x, y, speed);
}

/* 0x0204066C */
void func_arm9_0204066C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u8 mode = func_arm9_02049800(t);
    u16 goal = func_arm9_02049800(t);
    s8 speed = func_arm9_02049800(t);
    MapChar *c = sub_02062338(goal);
    if (c != 0) {
        sub_02064800(i, mode, c->x.h.hi, c->y.h.hi, speed);
    }
}

/* 0x020406E4 */
void func_arm9_020406E4(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u8 mode = func_arm9_02049800(t);
    u16 goal = func_arm9_02049800(t);
    s8 speed = func_arm9_02049800(t);
    MapChar *c;
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    c = sub_02062370(goal);
    if (c == 0) {
        return;
    }
    sub_0206486c(i, mode, c->x.h.hi, c->y.h.hi, speed);
}

/* 0x02040764 */
void func_arm9_02040764(ScriptThread *t)
{
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u16 i = func_arm9_02049800(t);
    u8 mode = func_arm9_02049800(t);
    u16 place = func_arm9_02049800(t);
    s8 speed = func_arm9_02049800(t);

    func_ov00_022047F4(place, &x0, &y0, &x1, &y1, 0);
    x0 = x0 << 3;
    y0 = y0 << 3;
    x1 = x1 << 3;
    y1 = y1 << 3;
    x1 = x1 + 8;
    y1 = y1 + 8;
    sub_02064800(i, mode, (x1 + x0) / 2, (y1 + y0) / 2, speed);
}

/* 0x0204085C */
void func_arm9_0204085C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u8 mode = func_arm9_02049800(t);
    u16 place = func_arm9_02049800(t);
    s8 speed = func_arm9_02049800(t);
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;

    if (sub_0202eafc(0xc1d) == 0) {
        func_ov00_022048A4(place, &x0, &y0, &x1, &y1, 0);
        x1 = x1 << 3;
        y1 = y1 << 3;
        x0 = x0 << 3;
        y0 = y0 << 3;
        x1 = x1 + 8;
        y1 = y1 + 8;
        sub_0206486c(i, mode, (x1 + x0) / 2, (y1 + y0) / 2, speed);
    }
}

/* 0x0204096C */
void func_arm9_0204096C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u8 mode = func_arm9_02049800(t);
    u16 goal = func_arm9_02049800(t);
    s32 dx = func_arm9_02049800(t);
    s32 dy = func_arm9_02049800(t);
    s8 speed = func_arm9_02049800(t);
    MapChar *c = sub_02062338(goal);
    if (c == 0) {
        return;
    }
    sub_02064800(i, mode, c->x.h.hi + dx, c->y.h.hi + dy, speed);
}

/* 0x02040A08 */
void func_arm9_02040A08(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u8 mode = func_arm9_02049800(t);
    u16 goal = func_arm9_02049800(t);
    s32 dx = func_arm9_02049800(t);
    s32 dy = func_arm9_02049800(t);
    s8 speed = func_arm9_02049800(t);
    MapChar *c;

    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    c = sub_02062370(goal);
    if (c != 0) {
        sub_0206486c(i, mode, c->x.h.hi + dx, c->y.h.hi + dy, speed);
    }
}

/* 0x02040AB8 */
void func_arm9_02040AB8(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0206501c(i) != 0) {
        return;
    }
    t->pc -= 2;
    func_arm9_0203EC50(t);
}

/* 0x02040AF0 */
void func_arm9_02040AF0(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    if (sub_02065048(i) != 0) {
        return;
    }
    t->pc -= 2;
    func_arm9_0203EC50(t);
}

/* 0x02040B40 */
void func_arm9_02040B40(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s32 v = func_arm9_02049800(t);
    sub_020667e4(i, v);
}

/* 0x02040B6C */
void func_arm9_02040B6C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s32 v = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_020669c4(i, v);
}

/* 0x02040BB0 */
void func_arm9_02040BB0(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066ba4(i);
}

/* 0x02040BC8 */
void func_arm9_02040BC8(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066bdc(i);
}

/* 0x02040BF8 */
void func_arm9_02040BF8(ScriptThread *t)
{
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    s32 speed = func_arm9_02049800(t);
    func_ov00_02203818(x, y, speed);
}

/* 0x02040C30 */
void func_arm9_02040C30(ScriptThread *t)
{
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    s32 speed = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    func_ov00_022039EC(x, y, speed);
}

/* 0x02040C80 */
void func_arm9_02040C80(ScriptThread *t)
{
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    s32 speed = func_arm9_02049800(t);
    func_ov00_02203BC0(x, y, speed);
}

/* 0x02040CB8 */
void func_arm9_02040CB8(ScriptThread *t)
{
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    s32 speed = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    func_ov00_02203CF0(x, y, speed);
}

/* 0x02040D08 */
void func_arm9_02040D08(ScriptThread *t)
{
    if (func_ov00_02203EA0() != 0) {
        return;
    }
    t->pc -= 1;
    func_arm9_0203EC50(t);
}

/* 0x02040D34 */
void func_arm9_02040D34(ScriptThread *t)
{
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    if (func_ov00_02203EC4() != 0) {
        return;
    }
    t->pc -= 1;
    func_arm9_0203EC50(t);
}

/* 0x02040D74 */
void func_arm9_02040D74(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    u8 c = func_arm9_02049800(t);
    sub_020650d0(i, b, c);
}

/* 0x02040DB0 */
void func_arm9_02040DB0(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    u8 c = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02065130(i, b, c);
}

/* 0x02040E04 */
void func_arm9_02040E04(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_020660c4(i);
}

/* 0x02040E1C */
void func_arm9_02040E1C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_020660e0(i);
}

/* 0x02040E4C */
void func_arm9_02040E4C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0206550c(i) != 0) {
        return;
    }
    t->pc -= 2;
    func_arm9_0203EC50(t);
}

/* 0x02040E84 */
void func_arm9_02040E84(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    if (sub_02065538(i) != 0) {
        return;
    }
    t->pc -= 2;
    func_arm9_0203EC50(t);
}

/* 0x02040ED4 */
void func_arm9_02040ED4(ScriptThread *t)
{
    sub_02065564();
}

/* 0x02040EE0 */
void func_arm9_02040EE0(ScriptThread *t)
{
    if (sub_0202eafc(0xc1d) == 0) {
        sub_020655c0();
    }
}

/* 0x02040F00 */
void func_arm9_02040F00(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    s16 c = func_arm9_02049800(t);
    s16 d = func_arm9_02049800(t);
    if (d >= 1000) {
        sub_02065784(i, b, c, d - 1000);
        return;
    }
    sub_0206561c(i, b, c, d);
}

/* 0x02040F78 */
void func_arm9_02040F78(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    s16 c = func_arm9_02049800(t);
    s16 d = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    if (d >= 1000) {
        sub_02065840(i, b, c, d - 1000);
    } else {
        sub_020656d0(i, b, c, d);
    }
}

/* 0x02041008 */
void func_arm9_02041008(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    s16 c = func_arm9_02049800(t);
    s8 d = func_arm9_02049800(t);
    sub_020658fc(i, b, c, d);
}

/* 0x02041058 */
void func_arm9_02041058(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    s16 c = func_arm9_02049800(t);
    s8 d = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_020659c0(i, b, c, d);
}

/* 0x020410C0 */
void func_arm9_020410C0(ScriptThread *t)
{
    sub_02065a84();
}

/* 0x020410CC */
void func_arm9_020410CC(ScriptThread *t)
{
    if (sub_0202eafc(0xc1d) == 0) {
        sub_02065ad4();
    }
}

/* 0x020410EC */
void func_arm9_020410EC(ScriptThread *t)
{
    sub_02065b24(func_arm9_02049800(t));
}

/* 0x020410FC */
void func_arm9_020410FC(ScriptThread *t)
{
    s16 v = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02065b88(v);
}

/* 0x02041128 */
void func_arm9_02041128(ScriptThread *t)
{
    sub_02065bec(func_arm9_02049800(t));
}

/* 0x0204113C */
void func_arm9_0204113C(ScriptThread *t)
{
    u8 v = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02065c50(v);
}

/* 0x02041168 */
void func_arm9_02041168(ScriptThread *t)
{
    sub_02065cb4();
}

/* 0x02041174 */
void func_arm9_02041174(ScriptThread *t)
{
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02065d04();
}

/* 0x02041194 */
void func_arm9_02041194(ScriptThread *t)
{
    sub_02065d54();
}

/* 0x020411A0 */
void func_arm9_020411A0(ScriptThread *t)
{
    if (sub_0202eafc(0xc1d) == 0) {
        sub_02065da4();
    }
}

/* 0x020411C0 */
void func_arm9_020411C0(ScriptThread *t)
{
    sub_02065df4(func_arm9_02049800(t));
}

/* 0x020411D0 */
void func_arm9_020411D0(ScriptThread *t)
{
    s16 v = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02065e58(v);
}

/* 0x020411FC */
void func_arm9_020411FC(ScriptThread *t)
{
    sub_02065ebc();
}

/* 0x02041208 */
void func_arm9_02041208(ScriptThread *t)
{
    if (sub_0202eafc(0xc1d) == 0) {
        sub_02065f0c();
    }
}

/* 0x02041228 */
void func_arm9_02041228(ScriptThread *t)
{
    sub_02065f5c();
}

/* 0x02041234 */
void func_arm9_02041234(ScriptThread *t)
{
    if (sub_0202eafc(0xc1d) == 0) {
        sub_02065fac();
    }
}

/* 0x02041254 */
void func_arm9_02041254(ScriptThread *t)
{
    sub_02065ffc(func_arm9_02049800(t));
}

/* 0x02041264 */
void func_arm9_02041264(ScriptThread *t)
{
    s16 v = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066060(v);
}

/* 0x02041290 */
void func_arm9_02041290(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066c14(i);
}

/* 0x020412A8 */
void func_arm9_020412A8(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066c24(i);
}

/* 0x020412D8 */
void func_arm9_020412D8(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066c34(i);
}

/* 0x020412F0 */
void func_arm9_020412F0(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066c44(i);
}

/* 0x02041320 */
void func_arm9_02041320(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s32 dir = func_arm9_02049800(t);
    void *c = sub_02062338(i);
    if (c == 0) {
        return;
    }
    sub_02062b9c(c, dir);
}

/* 0x0204135C */
void func_arm9_0204135C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s32 dir = func_arm9_02049800(t);
    void *c;
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    c = sub_02062370(i);
    if (c == 0) {
        return;
    }
    sub_02062b9c(c, dir);
}

/* 0x020413AC */
void func_arm9_020413AC(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066c54(i);
}

/* 0x020413C4 */
void func_arm9_020413C4(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066c64(i);
}

/* 0x020413F4 */
void func_arm9_020413F4(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066c74(i);
}

/* 0x0204140C */
void func_arm9_0204140C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066c84(i);
}

/* 0x0204143C */
void func_arm9_0204143C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s32 v = func_arm9_02049800(t);
    void *c = sub_02062338(i);
    if (c == 0) {
        return;
    }
    sub_02062b8c(c, v);
}

/* 0x02041478 */
void func_arm9_02041478(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    s32 v = func_arm9_02049800(t);
    void *c;
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    c = sub_02062370(i);
    if (c == 0) {
        return;
    }
    sub_02062b8c(c, v);
}

/* 0x020414C8 */
void func_arm9_020414C8(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066c94(i);
}

/* 0x020414E0 */
void func_arm9_020414E0(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066ca4(i);
}

/* 0x02041510 */
void func_arm9_02041510(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066cb4(i);
}

/* 0x02041528 */
void func_arm9_02041528(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066cc4(i);
}

/* 0x02041558 */
void func_arm9_02041558(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066cd4(i);
}

/* 0x02041570 */
void func_arm9_02041570(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066ce4(i);
}

/* 0x020415A0 */
void func_arm9_020415A0(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066cf4(i);
}

/* 0x020415B8 */
void func_arm9_020415B8(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066d04(i);
}

/* 0x020415E8 */
void func_arm9_020415E8(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066d14(i);
}

/* 0x02041600 */
void func_arm9_02041600(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066d24(i);
}

/* 0x02041630 */
void func_arm9_02041630(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066d34(i);
}

/* 0x02041648 */
void func_arm9_02041648(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066d60(i);
}

/* 0x02041678 */
void func_arm9_02041678(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066d8c(i);
}

/* 0x02041690 */
void func_arm9_02041690(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066d9c(i);
}

/* 0x020416C0 */
void func_arm9_020416C0(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    sub_02066dac(i);
}

/* 0x020416D8 */
void func_arm9_020416D8(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066dbc(i);
}

/* 0x02041708: color behind the map */
void func_arm9_02041708(ScriptThread *t)
{
    u16 r = func_arm9_02049800(t);
    u16 g = func_arm9_02049800(t);
    u16 b = func_arm9_02049800(t);
    D_0218A4A0.unk5C = r | (g << 5) | (b << 10);
    sub_0204cba0(0x4000, 1, &D_0218A4A0.unk5C);
}

/* 0x02041760 */
void func_arm9_02041760(ScriptThread *t)
{
    u16 r = func_arm9_02049800(t);
    u16 g = func_arm9_02049800(t);
    u16 b = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    D_0218A504.unk5C = r | (g << 5) | (b << 10);
    sub_0204cbb4(0x4000, 1, &D_0218A504.unk5C);
}

/* 0x020417D4 */
void func_arm9_020417D4(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u16 v = func_arm9_02049800(t);
    sub_02066dcc(i, v);
}

/* 0x02041804 */
void func_arm9_02041804(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u16 v = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066e84(i, v);
}

/* 0x0204184C */
void func_arm9_0204184C(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u16 priority = func_arm9_02049800(t);
    MapChar *c = sub_02062338(i);
    if (c != 0) {
        c->priority = priority;
        c->priority2 = priority;
        if (c->priority > 3) {
            c->priority = 3;
            c->priority2 = 3;
        }
    }
}

/* 0x020418A0 */
void func_arm9_020418A0(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u16 priority = func_arm9_02049800(t);
    MapChar *c;
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    c = sub_02062370(i);
    if (c != 0) {
        c->priority = priority;
        c->priority2 = priority;
        if (c->priority > 3) {
            c->priority = 3;
            c->priority2 = 3;
        }
    }
}

/* 0x02041908 */
void func_arm9_02041908(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u16 v = func_arm9_02049800(t);
    sub_02066f3c(i, v);
}

/* 0x02041938 */
void func_arm9_02041938(ScriptThread *t)
{
    u16 i = func_arm9_02049800(t);
    u16 v = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066f54(i, v);
}

/* 0x02041980 */
void func_arm9_02041980(ScriptThread *t)
{
    func_ov00_022037B8(func_arm9_02049800(t));
}

/* 0x02041998 */
void func_arm9_02041998(ScriptThread *t)
{
    u16 v = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    func_ov00_022037C8(v);
}

/* 0x020419C8 */
void func_arm9_020419C8(ScriptThread *t)
{
    u16 species = func_arm9_02049800(t);
    s32 level = func_arm9_02049800(t);
    DigimonData *mon = sub_02032b4c(sub_02030c64(species));
    sub_02033000(mon->id);
    sub_020588f8(mon->id);
    SetDigimonLevel(mon, level);
}

/* 0x02041A18 */
void func_arm9_02041A18(ScriptThread *t)
{
    s32 what;
    s32 i;
    s32 v;
    s32 k;
    s32 n;

    what = func_arm9_02049800(t);
    i = func_arm9_02049800(t);
    switch (what) {
    case 0:
        n = sub_020cd124();
        v = 0;
        for (k = 0; k < n; k++) {
            v = (s16)(v + sub_020cd5f4(sub_020cd158(k)));
        }
        t->regs[i] = v;
        break;
    case 1:
        v = sub_020338c4(0);
        if (v > 10000) {
            v = 10000;
        }
        sub_0203dbac(0, v, 6);
        t->regs[i] = v;
        break;
    case 2:
        t->regs[i] = sub_020304f4();
        break;
    case 3:
        t->regs[i] = sub_02033c1c(func_arm9_02049800(t));
        break;
    }
}

/* 0x02041AF8 */
void func_arm9_02041AF8(ScriptThread *t)
{
    s32 v = func_arm9_02049800(t);
    func_arm9_02049800(t);
    if (v != 0) {
        return;
    }
    sub_02080a80();
    sub_02081110();
}

/* 0x02041B24 */
void func_arm9_02041B24(ScriptThread *t)
{
    s16 v = func_arm9_02049800(t);
    sub_0202a610(0xf);
    func_ov15_022A4CA0(t->index, v);
    func_arm9_0203EC50(t);
}

/* 0x02041B58 */
void func_arm9_02041B58(ScriptThread *t)
{
    s16 v;
    u16 item;
    func_arm9_0203E4F4();
    v = func_arm9_02049800(t);
    sub_0202ea98(0xc4c);
    item = v;
    if (sub_0205ecc8(item, 1) != 0 && (v < 0x56 || v > 0x8e)) {
        func_arm9_0203EC28(item);
    }
    sub_0203db84(0, sub_0203d528(v));
}

/* 0x02041BC8 */
void func_arm9_02041BC8(ScriptThread *t)
{
    s16 item = func_arm9_02049800(t);
    sub_0205ecc8(item, -1);
    sub_0203db84(0, sub_0203d528(item));
}

/* 0x02041BFC */
void func_arm9_02041BFC(ScriptThread *t)
{
    s16 item = func_arm9_020497B0(t, (s16)t->pc[1]);
    sub_0203db84(0, sub_0203d528(item));
    if (sub_0205ee2c((u16)item, 1) == 1) {
        t->pc += 2;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02041C54 */
void func_arm9_02041C54(ScriptThread *t)
{
    u16 item = func_arm9_020497B0(t, (s16)t->pc[1]);
    u16 no = func_arm9_020497B0(t, (s16)t->pc[2]);
    if (no == 0) {
        if (sub_0205ef5c(item) == 0) {
            t->pc += 3;
        } else {
            t->pc += t->pc[0];
        }
    } else {
        if (sub_0205ef5c(item) != 0) {
            t->pc += 3;
        } else {
            t->pc += t->pc[0];
        }
    }
}

/* 0x02041CF0. The commands from here on work with the variables 0x8009 to 0x8048 */
void func_arm9_02041CF0(ScriptThread *t)
{
    s16 no = t->pc[0];
    s16 v = func_arm9_020497B0(t, (s16)t->pc[1]);
    func_arm9_0203E8EC(no, v);
    t->pc += 2;
}

/* 0x02041D24 */
void func_arm9_02041D24(ScriptThread *t)
{
    s16 no = t->pc[0];
    s16 v = func_arm9_020497B0(t, (s16)t->pc[1]);
    if (v == D_0214B048[no + 0x7ff7]) {
        t->pc += 2;
        return;
    }
    t->pc -= 1;
    func_arm9_0203EC50(t);
}

/* 0x02041D84 */
void func_arm9_02041D84(ScriptThread *t)
{
    s16 no = t->pc[0];
    s16 v = func_arm9_020497B0(t, (s16)t->pc[1]);
    D_0214B048[no + 0x7ff7] += v;
    t->pc += 2;
}

/* 0x02041DCC */
void func_arm9_02041DCC(ScriptThread *t)
{
    s16 no = t->pc[0];
    s16 v = func_arm9_020497B0(t, (s16)t->pc[1]);
    D_0214B048[no + 0x7ff7] -= v;
    t->pc += 2;
}

/* 0x02041E14 */
void func_arm9_02041E14(ScriptThread *t)
{
    s32 yes = 0;
    s16 no = t->pc[1] & 0xfff;
    s16 v = func_arm9_020497B0(t, (s16)t->pc[2]);

    switch (t->pc[1] & 0xf000) {
    case 0:
        if (v == D_0214B048[no]) yes = 1;
        break;
    case 0x1000:
        if (D_0214B048[no] < v) yes = 1;
        break;
    case 0x2000:
        if (D_0214B048[no] > v) yes = 1;
        break;
    case 0x3000:
        if (D_0214B048[no] <= v) yes = 1;
        break;
    case 0x4000:
        if (D_0214B048[no] >= v) yes = 1;
        break;
    case 0x5000:
        if (v != D_0214B048[no]) yes = 1;
        break;
    }
    if (yes == 1) {
        t->pc += 3;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02041F4C. ROM bug: the number is cut to 12 bits, but 0x7ff7 is added to it as for a whole one (0x8009 and up); so do
   02041FB0 and 02042014. The place lies far behind the table; 02041E14 does it right */
void func_arm9_02041F4C(ScriptThread *t)
{
    s16 no = t->pc[1] & 0xfff;
    s16 v = func_arm9_020497B0(t, (s16)t->pc[2]);
    if ((v & D_0214B048[no + 0x7ff7]) != 0) {
        t->pc += 3;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02041FB0 */
void func_arm9_02041FB0(ScriptThread *t)
{
    s16 no = t->pc[1] & 0xfff;
    s16 v = func_arm9_020497B0(t, (s16)t->pc[2]);
    if ((v | D_0214B048[no + 0x7ff7]) != 0) {
        t->pc += 3;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02042014 */
void func_arm9_02042014(ScriptThread *t)
{
    s16 no = t->pc[1] & 0xfff;
    s16 v = func_arm9_020497B0(t, (s16)t->pc[2]);
    if (v == D_0214B048[no + 0x7ff7]) {
        t->pc += t->pc[0];
        func_arm9_0203EC50(t);
    } else {
        t->pc += 3;
    }
}

/* 0x02042088 */
void func_arm9_02042088(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    t->regs[i] = sub_02082090(func_arm9_02049800(t));
}

/* 0x020420B0 */
void func_arm9_020420B0(ScriptThread *t)
{
    s16 number = func_arm9_02049800(t);
    s16 mode = func_arm9_02049800(t);
    WaitTask *o;
    sub_020505f8(number, 0xffff, 0xffff, mode, 0);
    o = sub_02082320(func_arm9_020421BC, 0xf000);
    o->state = 0;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02042128 */
void func_arm9_02042128(ScriptThread *t)
{
    s16 number = func_arm9_02049800(t);
    s16 mode = func_arm9_02049800(t);
    s16 name = func_arm9_02049800(t);
    WaitTask *o;
    sub_020505f8(number, 0xffff, 0xffff, mode, name + 1);
    o = sub_02082320(func_arm9_020421BC, 0xf000);
    o->state = 0;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x020421BC */
void func_arm9_020421BC(void)
{
    WaitTask *o = sub_0208245c();
    ScriptThread *t;
    if (sub_02050c6c() != 0) {
        return;
    }
    t = func_arm9_0203E7B4((u8)o->thread);
    func_arm9_0203EBC4(t->index);
    sub_020823d8(o);
}

/* 0x020421F8: a sign over a character for 70 frames, main screen; 020422AC sub screen */
void func_arm9_020421F8(ScriptThread *t)
{
    s16 kind = func_arm9_02049800(t);
    s16 i = func_arm9_02049800(t);
    Rect16 r;
    WaitTask *o;

    r = sub_0202b618(i);
    o = sub_02082320(func_arm9_02042368, 0xf000);
    o->state = 0;
    o->thread = t->index;
    o->time = 70;
    o->sprite = sub_0207a944(0xe2, r.x + r.w, r.y, 0xf, 0);
    o->kind = kind;
    sub_0207c034(o->sprite, kind & ~0x100, 1);
    if ((kind & 0x100) == 0) {
        func_arm9_0203E950(t->index);
        func_arm9_0203EC50(t);
    }
}

/* 0x020422AC */
void func_arm9_020422AC(ScriptThread *t)
{
    s16 kind = func_arm9_02049800(t);
    s16 i = func_arm9_02049800(t);
    Rect16 r;
    WaitTask *o;

    r = sub_0202b6e8(i);
    o = sub_02082320(func_arm9_020423D8, 0xf000);
    o->state = 0;
    o->thread = t->index;
    o->time = 70;
    o->sprite = sub_0207aaa8(0xe2, r.x + r.w, r.y, 0xf, 0);
    o->kind = kind;
    sub_0207c078(o->sprite, kind & ~0x100, 1);
    if ((kind & 0x100) == 0) {
        func_arm9_0203E950(t->index);
        sub_0204bfa4(0x15);
        func_arm9_0203EC50(t);
    }
}

/* 0x02042368 */
void func_arm9_02042368(void)
{
    WaitTask *o = sub_0208245c();
    o->time -= 1;
    if (o->time >= 1 && sub_0202eafc(0xbbb) == 0) {
        return;
    }
    sub_0207ac54(o->sprite);
    if ((o->kind & 0x100) == 0) {
        ScriptThread *t = func_arm9_0203E7B4((u8)o->thread);
        func_arm9_0203EBC4(t->index);
    }
    sub_020823d8(o);
}

/* 0x020423D8 */
void func_arm9_020423D8(void)
{
    WaitTask *o = sub_0208245c();
    o->time -= 1;
    if (o->time >= 1) {
        return;
    }
    sub_0207ad14(o->sprite);
    if ((o->kind & 0x100) == 0) {
        ScriptThread *t = func_arm9_0203E7B4((u8)o->thread);
        func_arm9_0203EBC4(t->index);
    }
    sub_020823d8(o);
}

/* 0x02042434 */
void func_arm9_02042434(ScriptThread *t)
{
    s32 i = func_arm9_0203E6CC(SCRIPT_AT(func_arm9_02049880(t)), 0);
    if (t->index >= i) {
        return;
    }
    func_arm9_0203E960(i, 1);
}

/* 0x02042474. ROM bug: the thread gets the place in the script file as its address (02042520 adds the start of the file) */
void func_arm9_02042474(ScriptThread *t)
{
    s32 script = func_arm9_02049880(t);
    s16 reg = func_arm9_02049800(t);
    t->regs[reg] = func_arm9_0203E6CC((u16 *)script, 0);
}

/* 0x020424A8 */
void func_arm9_020424A8(ScriptThread *t)
{
    u8 i = func_arm9_0203E6CC(SCRIPT_AT(func_arm9_02049880(t)), 0);
    s16 k = 0;
    ScriptThread *child = &D_0214B208[i];
    while (1) {
        if (t->children[k] == 0xff) {
            break;
        }
        k++;
    }
    t->children[k] = i;
    child->parent = t->index;
    if (t->index < i) {
        func_arm9_0203E960(i, 1);
    }
}

/* 0x02042520 */
void func_arm9_02042520(ScriptThread *t)
{
    u16 *pc = SCRIPT_AT(func_arm9_02049880(t));
    s16 k = func_arm9_02049800(t);
    u8 i = func_arm9_0203E6CC(pc, 0);
    ScriptThread *child;

    t->children[k] = i;
    child = &D_0214B208[i];
    child->parent = t->index;
    if (t->sprite != 0xffff) {
        child->sprite = t->sprite;
        child->flags |= 0x20;
    }
    if (t->sprite2 != 0xffff) {
        child->sprite2 = t->sprite2;
        child->flags |= 0x40;
    }
    if (t->index < i) {
        func_arm9_0203E960(i, 1);
    }
}

/* 0x020425D0 */
void func_arm9_020425D0(ScriptThread *t)
{
    s16 k = func_arm9_02049800(t);
    if (t->children[k] == 0xff) {
        return;
    }
    t->pc -= 2;
    func_arm9_0203EC50(t);
}

/* 0x02042604 */
void func_arm9_02042604(ScriptThread *t)
{
    if (func_arm9_0203E924(func_arm9_02049800(t)) == 1) {
        return;
    }
    t->pc -= 2;
    func_arm9_0203EC50(t);
}

/* 0x02042638 */
void func_arm9_02042638(ScriptThread *t)
{
    func_arm9_02042660(0, 4);
}

/* 0x0204264C */
void func_arm9_0204264C(ScriptThread *t)
{
    func_arm9_020426C8(0, 4);
}

/* 0x02042660: fades the main screen out to color a, b steps; 020426C8 the sub screen; 020427B0, 02042818 in again */
void func_arm9_02042660(s16 a, s16 b)
{
    sub_0204cca4(0, 0x100, 0, a, b);
    sub_0204cca4(0x900, 0x100, 0, a, b);
    sub_0204cca4(0xa00, 0x310, 0, a, b);
    D_0214AFFD = 1;
}

/* 0x020426C8 */
void func_arm9_020426C8(s16 a, s16 b)
{
    sub_0204cd00(0, 0x100, 0, a, b);
    sub_0204cd00(0x900, 0x100, 0, a, b);
    sub_0204cd00(0xa00, 0x310, 0, a, b);
    D_0214AFFB = 1;
}

/* 0x02042730 */
void func_arm9_02042730(ScriptThread *t)
{
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    func_arm9_02042660(a, b);
}

/* 0x02042758 */
void func_arm9_02042758(ScriptThread *t)
{
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    func_arm9_020426C8(a, b);
}

/* 0x02042780 */
void func_arm9_02042780(ScriptThread *t)
{
    func_ov00_022035F0();
    func_arm9_020427B0(0, 4);
}

/* 0x02042798 */
void func_arm9_02042798(ScriptThread *t)
{
    func_ov00_02203628();
    func_arm9_02042818(0, 4);
}

/* 0x020427B0 */
void func_arm9_020427B0(s16 a, s16 b)
{
    sub_0204cd5c(0, 0x100, 0, a, b);
    sub_0204cd5c(0x900, 0x100, 0, a, b);
    sub_0204cd5c(0xa00, 0x300, 0, a, b);
    D_0214AFFD = 0;
}

/* 0x02042818 */
void func_arm9_02042818(s16 a, s16 b)
{
    sub_0204cdb4(0, 0x100, 0, a, b);
    sub_0204cdb4(0x900, 0x100, 0, a, b);
    sub_0204cdb4(0xa00, 0x300, 0, a, b);
    D_0214AFFB = 0;
}

/* 0x02042880 */
void func_arm9_02042880(ScriptThread *t)
{
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    func_ov00_022035F0();
    func_arm9_020427B0(a, b);
}

/* 0x020428B0 */
void func_arm9_020428B0(ScriptThread *t)
{
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    func_ov00_02203628();
    func_arm9_02042818(a, b);
}

/* 0x020428E0 */
void func_arm9_020428E0(ScriptThread *t)
{
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    s16 c = func_arm9_02049800(t);
    D_0214AFFD = 0;
    func_ov00_022035F0();
    sub_0202e110(a, b, c);
}

/* 0x02042934 */
void func_arm9_02042934(ScriptThread *t)
{
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    s16 c = func_arm9_02049800(t);
    D_0214AFFB = 0;
    func_ov00_02203628();
    sub_0202e1bc(a, b, c);
}

/* 0x02042988: the picture of the main screen comes back, the thread waits; 020429E4 sub screen */
void func_arm9_02042988(ScriptThread *t)
{
    FadeTask *o = sub_02082320(func_arm9_0203E9DC, 0xf000);
    o->state = 0;
    o->wait = 0;
    o->step = 4;
    o->level = -(o->step << 2);
    o->goal = 0;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x020429E4 */
void func_arm9_020429E4(ScriptThread *t)
{
    FadeTask *o = sub_02082320(func_arm9_0203EA9C, 0xf000);
    o->state = 0;
    o->wait = 0;
    o->step = 4;
    o->level = -(o->step << 2);
    o->goal = 0;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02042A40: it goes dark; 02042A9C sub screen */
void func_arm9_02042A40(ScriptThread *t)
{
    FadeTask *o = sub_02082320(func_arm9_0203E9DC, 0xf000);
    o->state = 0;
    o->wait = 0;
    o->step = -4;
    o->level = 0;
    o->goal = o->step << 2;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02042A9C */
void func_arm9_02042A9C(ScriptThread *t)
{
    FadeTask *o = sub_02082320(func_arm9_0203EA9C, 0xf000);
    o->state = 0;
    o->wait = 0;
    o->step = -4;
    o->level = 0;
    o->goal = o->step << 2;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02042AF8 */
void func_arm9_02042AF8(ScriptThread *t)
{
    if (sub_0204cf78(-1) == 0) {
        if (D_0214AFFD == 0) {
            return;
        }
        D_0214AFFD = 0;
        func_ov00_022033B0();
        return;
    }
    t->pc -= 1;
    func_arm9_0203EC50(t);
}

/* 0x02042B4C */
void func_arm9_02042B4C(ScriptThread *t)
{
    if (sub_0204cf8c(-1) == 0) {
        if (D_0214AFFB == 0) {
            return;
        }
        D_0214AFFB = 0;
        func_ov00_022034D0();
        return;
    }
    t->pc -= 1;
    func_arm9_0203EC50(t);
}

/* 0x02042BA0 */
void func_arm9_02042BA0(ScriptThread *t)
{
    s16 mode = func_arm9_02049800(t);
    sub_0202ea00(0xc27);
    if (sub_0202eafc(0xc2a) != 0) {
        t->pc -= 2;
        func_arm9_0203EC50(t);
        return;
    }
    if (D_0214B004 & 1) {
        return;
    }
    D_0214B004 |= 1;
    func_arm9_02042CA8(t, mode);
    sub_0202ea00(0xc28);
}

/* 0x02042C20 */
void func_arm9_02042C20(ScriptThread *t)
{
    s16 mode = func_arm9_02049800(t);
    sub_020537a0(0x14);
    sub_0202ea00(0xc27);
    if (sub_0202eafc(0xc2a) != 0) {
        t->pc -= 2;
        func_arm9_0203EC50(t);
        return;
    }
    if ((D_0214B004 & 2) == 0) {
        D_0214B004 |= 2;
        func_arm9_02042CA8(t, mode);
        sub_0202ea00(0xc28);
    }
}

/* 0x02042CA8 */
void func_arm9_02042CA8(ScriptThread *t, s32 mode)
{
    WaitTask *o;

    if (D_0214B004 & 1) {
        sub_02050c88(mode, 0);
        o = sub_02082320(func_arm9_02042D60, 0x106);
        D_0214B004 |= 4;
    } else if (D_0214B004 & 2) {
        sub_02050ccc(mode, 0);
        o = sub_02082320(func_arm9_02042D98, 0x106);
        D_0214B004 |= 8;
    }
    sub_0203d324();
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02042D60 */
void func_arm9_02042D60(void)
{
    WaitTask *o = sub_0208245c();
    if (D_0214B004 & 4) {
        return;
    }
    func_arm9_0203EBC4(o->thread);
    sub_020823d8(o);
}

/* 0x02042D98 */
void func_arm9_02042D98(void)
{
    WaitTask *o = sub_0208245c();
    if (D_0214B004 & 8) {
        return;
    }
    func_arm9_0203EBC4(o->thread);
    sub_020823d8(o);
}

/* 0x02042DD0: closes the message box of the main screen; 02042E40 sub screen */
void func_arm9_02042DD0(ScriptThread *t)
{
    MessageBox *box;
    WaitTask *o;

    if ((D_0214B004 & 1) == 0) {
        return;
    }
    box = sub_02082478(D_021699F0);
    box->state = 10000;
    o = sub_02082320(func_arm9_02042EB0, 0x105);
    o->thread = t->index;
    sub_0203d3dc();
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02042E40 */
void func_arm9_02042E40(ScriptThread *t)
{
    MessageBox *box;
    WaitTask *o;

    if ((D_0214B004 & 2) == 0) {
        return;
    }
    box = sub_02082478(D_021699FC);
    box->state = 10000;
    o = sub_02082320(func_arm9_02042F18, 0x105);
    o->thread = t->index;
    sub_0203d3dc();
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02042EB0 */
void func_arm9_02042EB0(void)
{
    WaitTask *o = sub_0208245c();
    if (D_021699F0 != 0) {
        return;
    }
    func_arm9_0203EBC4(o->thread);
    sub_020823d8(o);
    sub_0202ea98(0xc29);
    sub_0202ea98(0xc28);
    sub_0202ea98(0xc26);
    sub_0202ea98(0xc2a);
}

/* 0x02042F18 */
void func_arm9_02042F18(void)
{
    WaitTask *o = sub_0208245c();
    if (D_021699FC != 0) {
        return;
    }
    func_arm9_0203EBC4(o->thread);
    sub_020823d8(o);
    sub_0202ea98(0xc29);
    sub_0202ea98(0xc28);
    sub_0202ea98(0xc26);
    sub_0202ea98(0xc2a);
    sub_020537b4(0x14);
}

/* 0x02042F88 */
void func_arm9_02042F88(void)
{
    SpeechTask *o;
    MessageBox *box;
    BoxPlace place;
    u16 color;

    o = sub_0208245c();
    box = sub_02082478(D_021699F0);
    if (box == 0) {
        o->state = 10000;
    }
    switch (o->state) {
    case 0:
        sub_0205093c(&place, o->mode, o->id);
        sub_0204fbf8(box->window, place.x, place.y);
        if (o->color & 1) {
            color = 6;
        } else {
            color = 2;
        }
        sub_0203d390(o->number / 100 + 0x22);
        D_0214B008 = o->text = sub_0203bfc4(sub_0203d40c(o->number % 100), o->window, 5, 2, 0x10, 4, 2, color);
        func_arm9_02043294(o);
        func_arm9_0204351C(o);
        func_arm9_0204367C(o);
        o->state = 300;
        return;
    case 300:
        if (sub_0203d21c(o->text) == 1) {
            return;
        }
        break;
    case 10000:
        break;
    default:
        return;
    }
    func_arm9_0203EBC4(o->thread);
    D_0214B008 = 0;
    sub_020823d8(o);
}

/* 0x020430F0 */
void func_arm9_020430F0(void)
{
    SpeechTask *o;
    MessageBox *box;
    BoxPlace place;
    u16 color;

    o = sub_0208245c();
    box = sub_02082478(D_021699FC);
    if (box == 0) {
        o->state = 10000;
    }
    switch (o->state) {
    case 0:
        sub_02050a04(&place, o->mode, o->id);
        sub_0204fbf8(box->window, place.x, place.y);
        if (o->color & 1) {
            color = 6;
        } else {
            color = 2;
        }
        sub_0203d390(o->number / 100 + 0x22);
        D_0214B010 = o->text = sub_0203bfc4(sub_0203d40c(o->number % 100), o->window, 5, 2, 0x10, 4, 2, color);
        o->state++;
        return;
    case 1:
        func_arm9_020433D8(o);
        func_arm9_020435CC(o);
        func_arm9_02043798(o);
        o->state = 300;
        return;
    case 300:
        if (sub_0203d21c(o->text) == 1) {
            return;
        }
        break;
    case 10000:
        break;
    default:
        return;
    }
    func_arm9_0203EBC4(o->thread);
    D_0214B010 = 0;
    sub_020823d8(o);
}

/* 0x02043294: the arrow of the message box, at the side of who speaks */
void func_arm9_02043294(SpeechTask *o)
{
    MessageBox *box;
    MessageWindow *win;
    BoxPlace place;
    u32 mode;
    s16 top;
    s16 left;
    s32 line;
    s16 y;
    s16 x;
    s16 below;

    box = sub_02082478(D_021699F0);
    win = sub_0204fbdc(o->window);
    if (box->sprite0 != 0xffff) {
        sub_0207ac54(box->sprite0);
        box->sprite0 = 0xffff;
    }
    mode = o->mode;
    if (mode > 0xfff0) {
        return;
    }
    sub_0205093c(&place, mode, o->id);
    top = place.y << 3;
    left = place.x << 3;
    line = win->y;
    if (place.targetY < top) {
        below = 0;
    } else {
        line += 6;
        below = 1;
    }
    y = line << 3;
    if (place.targetX - left < 0x40) {
        x = win->x * 8 + 0x29;
    } else if (place.targetX - left > 0x77) {
        x = win->x * 8 + 0x6f;
    } else {
        x = place.targetX - 8;
    }
    box->sprite0 = sub_0207a944(0x15b, x, y, 0xb, 0);
    sub_0207c034(box->sprite0, below, -1);
    sub_0207d260(box->sprite0, 0);
    sub_0207d320(box->sprite0, 0x80);
}

/* 0x020433D8 */
void func_arm9_020433D8(SpeechTask *o)
{
    MessageBox *box;
    MessageWindow *win;
    BoxPlace place;
    u32 mode;
    s16 top;
    s16 left;
    s32 line;
    s16 y;
    s16 x;
    s16 below;

    box = sub_02082478(D_021699FC);
    win = sub_0204fbdc(o->window);
    if (box->sprite0 != 0xffff) {
        sub_0207ad14(box->sprite0);
        box->sprite0 = 0xffff;
    }
    mode = o->mode;
    if (mode > 0xfff0) {
        return;
    }
    sub_02050a04(&place, mode, o->id);
    top = place.y << 3;
    left = place.x << 3;
    line = win->y;
    if (place.targetY < top) {
        below = 0;
    } else {
        line += 6;
        below = 1;
    }
    y = line << 3;
    if (place.targetX - left < 0x40) {
        x = win->x * 8 + 0x29;
    } else if (place.targetX - left > 0x77) {
        x = win->x * 8 + 0x6f;
    } else {
        x = place.targetX - 8;
    }
    box->sprite0 = sub_0207aaa8(0x15b, x, y, 0xb, 0);
    sub_0207c078(box->sprite0, below, -1);
    sub_0207d298(box->sprite0, 0);
    sub_0207d358(box->sprite0, 0x80);
}

/* 0x0204351C: the face; 020435CC sub screen. ROM bug: both compare with 0xfff, "none" is 0xffff */
void func_arm9_0204351C(SpeechTask *o)
{
    MessageBox *box = sub_02082478(D_021699F0);
    MessageWindow *win = sub_0204fbdc(o->window);

    if (box->sprite2 != 0xfff) {
        sub_0207ac54(box->sprite2);
        box->sprite2 = 0xffff;
    }
    if (o->face == 0xffff) {
        return;
    }
    box->sprite2 = sub_0207a944(o->face, (win->x + 1) * 8, (win->y + 2) * 8, 0xc, 0);
    sub_0207d260(box->sprite2, 0);
    sub_0207d320(box->sprite2, 0);
}

/* 0x020435CC */
void func_arm9_020435CC(SpeechTask *o)
{
    MessageBox *box = sub_02082478(D_021699FC);
    MessageWindow *win = sub_0204fbdc(o->window);

    if (box->sprite2 != 0xfff) {
        sub_0207ad14(box->sprite2);
        box->sprite2 = 0xffff;
    }
    if (o->face == 0xffff) {
        return;
    }
    box->sprite2 = sub_0207aaa8(o->face, (win->x + 1) * 8, (win->y + 2) * 8, 0xc, 0);
    sub_0207d298(box->sprite2, 0);
    sub_0207d358(box->sprite2, 0);
}

/* 0x0204367C: the name of who speaks */
void func_arm9_0204367C(SpeechTask *o)
{
    MessageBox *box = sub_02082478(D_021699F0);
    MessageWindow *win = sub_0204fbdc(o->window);

    if (box->text != 0) {
        sub_0207ac54(box->sprite1);
        sub_0203d174(box->text);
        box->sprite1 = 0xffff;
        box->text = 0;
    }
    if (o->name != 0xffff) {
        box->text = sub_0203c984(func_arm9_020438B4((s16)o->name), (win->x + 3) * 8 - 8, win->y * 8, 0xd, 1, 0, 1, 0);
        box->sprite1 = sub_0207a944(0x15b, (win->x + 2) * 8 - 8, win->y * 8 - 2, 0xb, 0);
        sub_0207c034(box->sprite1, 2, -1);
        sub_0207d260(box->sprite1, 0);
        sub_0207d320(box->sprite1, 0x7e);
    }
}

/* 0x02043798 */
void func_arm9_02043798(SpeechTask *o)
{
    MessageBox *box = sub_02082478(D_021699FC);
    MessageWindow *win = sub_0204fbdc(o->window);

    if (box->text != 0) {
        sub_0207ad14(box->sprite1);
        sub_0203d1c0(box->text);
        box->sprite1 = 0xffff;
        box->text = 0;
    }
    if (o->name != 0xffff) {
        box->text = sub_0203cc88(func_arm9_020438B4((s16)o->name), (win->x + 3) * 8 - 8, win->y * 8, 0xd, 1, 0, 1, 0);
        box->sprite1 = sub_0207aaa8(0x15b, (win->x + 2) * 8 - 8, win->y * 8 - 2, 0xb, 0);
        sub_0207c078(box->sprite1, 2, -1);
        sub_0207d298(box->sprite1, 0);
        sub_0207d358(box->sprite1, 0x7e);
    }
}

/* 0x020438B4: the name of a person (below 1000), 02043748 (below 1500), the player, the Digimon of the party. ROM bug: no
   return value for 0x64a and above, i stays in r0 */
u16 *func_arm9_020438B4(s32 i)
{
    if (i < 1000) {
        return sub_0203d720(i);
    }
    if (i < 1500) {
        return sub_0203d748(i - 1000);
    }
    if (i < 1500 + 10) {
        return (u16 *)g_021357C8.name;
    }
    if (i < 1500 + 110) {
        return sub_0203d75c(i - 1510);
    }
}

/* 0x02043930: a Digimon speaks, main screen; 02043A34 sub screen */
void func_arm9_02043930(ScriptThread *t)
{
    s16 number = func_arm9_02049800(t);
    s16 who = func_arm9_02049800(t);
    SpeechTask *o;
    MessageBox *box;
    DigimonData *mon;
    s32 kind;

    if (sub_0202eafc(0xc27) != 0) {
        return;
    }
    o = sub_02082320(func_arm9_02042F88, 0x107);
    box = sub_02082478(D_021699F0);
    mon = sub_02032b4c(who - 10000);
    kind = mon->unk1D;
    number = number - D_0211DA6C[6];
    number = D_0211DA6C[kind] + number;
    o->state = 0;
    o->wait = 0;
    o->color = 1;
    o->number = number;
    o->name = who - 8490;
    o->face = sub_020306ec(mon->species);
    o->window = box->window;
    o->mode = box->mode;
    o->id = box->id;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02043A34 */
void func_arm9_02043A34(ScriptThread *t)
{
    s16 number = func_arm9_02049800(t);
    s16 who = func_arm9_02049800(t);
    SpeechTask *o;
    MessageBox *box;
    DigimonData *mon;
    s32 kind;

    if (sub_0202eafc(0xc27) != 0) {
        return;
    }
    o = sub_02082320(func_arm9_020430F0, 0x107);
    box = sub_02082478(D_021699FC);
    mon = sub_02032b4c(who - 10000);
    kind = mon->unk1D;
    number = number - D_0211DA6C[6];
    number = D_0211DA6C[kind] + number;
    o->state = 0;
    o->wait = 0;
    o->color = 1;
    o->number = number;
    o->name = who - 8490;
    o->face = sub_020306ec(mon->species);
    o->window = box->window;
    o->mode = box->mode;
    o->id = box->id;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02043B38 */
void func_arm9_02043B38(ScriptThread *t)
{
    s16 who = func_arm9_02049800(t);
    s16 mode = func_arm9_02049800(t);
    if (sub_0202eafc(0xc27) != 0) {
        return;
    }
    if (D_0214B004 & 1) {
        return;
    }
    D_0214B004 |= 1;
    sub_02032b4c(who - 10000);
    func_arm9_02042CA8(t, mode);
    sub_0202ea00(0xc2a);
}

/* 0x02043BB0 */
void func_arm9_02043BB0(ScriptThread *t)
{
    s16 who = func_arm9_02049800(t);
    s16 mode = func_arm9_02049800(t);
    if (sub_0202eafc(0xc27) != 0) {
        return;
    }
    if (D_0214B004 & 2) {
        return;
    }
    D_0214B004 |= 2;
    sub_02032b4c(who - 10000);
    func_arm9_02042CA8(t, mode);
    sub_0202ea00(0xc2a);
}

/* 0x02043C28 */
void func_arm9_02043C28(ScriptThread *t)
{
    s16 mode = func_arm9_02049800(t);
    if (D_0214B004 & 2) {
        return;
    }
    D_0214B004 |= 2;
    func_arm9_02042CA8(t, mode);
    sub_0202ea00(0xc29);
}

/* 0x02043C6C: the next ones work with the variables of a child or of the parent */
void func_arm9_02043C6C(ScriptThread *t)
{
    s16 k = func_arm9_02049800(t);
    s16 i = func_arm9_02049800(t);
    s16 v = func_arm9_02049800(t);
    ScriptThread *child = func_arm9_0203E7B4(t->children[k]);
    if (child != 0) {
        child->regs[i] = v;
    }
}

/* 0x02043CB0 */
void func_arm9_02043CB0(ScriptThread *t)
{
    s16 to = func_arm9_02049800(t);
    s16 k = func_arm9_02049800(t);
    s16 from = func_arm9_02049800(t);
    ScriptThread *child = func_arm9_0203E7B4(t->children[k]);
    if (child != 0) {
        t->regs[to] = child->regs[from];
    }
}

/* 0x02043D00 */
void func_arm9_02043D00(ScriptThread *t)
{
    s16 k = func_arm9_02049800(t);
    s16 i = func_arm9_02049800(t);
    s16 v = func_arm9_02049800(t);
    ScriptThread *child = func_arm9_0203E7B4(t->children[k]);
    if (child != 0) {
        child->regs[i] += v;
    }
}

/* 0x02043D54 */
void func_arm9_02043D54(ScriptThread *t)
{
    s16 k = func_arm9_02049800(t);
    s16 i = func_arm9_02049800(t);
    s16 v = func_arm9_02049800(t);
    ScriptThread *child = func_arm9_0203E7B4(t->children[k]);
    if (child != 0) {
        child->regs[i] -= v;
    }
}

/* 0x02043DA8 */
void func_arm9_02043DA8(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    s16 v = func_arm9_02049800(t);
    ScriptThread *parent = func_arm9_0203E7B4(t->parent);
    if (parent != 0) {
        parent->regs[i] = v;
    }
}

/* 0x02043DDC */
void func_arm9_02043DDC(ScriptThread *t)
{
    s16 from = func_arm9_02049800(t);
    s16 to = func_arm9_02049800(t);
    ScriptThread *parent = func_arm9_0203E7B4(t->parent);
    if (parent != 0) {
        parent->regs[to] = t->regs[from];
    }
}

/* 0x02043E1C */
void func_arm9_02043E1C(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    s16 v = func_arm9_02049800(t);
    if (v != t->regs[i]) {
        t->pc -= 3;
        func_arm9_0203EC50(t);
    }
}

/* 0x02043E5C */
void func_arm9_02043E5C(ScriptThread *t)
{
    u16 keys = func_arm9_02049800(t);
    if ((sub_02080abc() & keys) == 0) {
        t->pc -= 2;
    }
    func_arm9_0203EC50(t);
}

/* 0x02043E8C */
void func_arm9_02043E8C(ScriptThread *t)
{
    s16 flag = func_arm9_02049800(t);
    s16 v = func_arm9_02049800(t);
    if (v != sub_0202eafc(flag)) {
        t->pc -= 3;
    }
    func_arm9_0203EC50(t);
}

/* 0x02043ECC */
void func_arm9_02043ECC(ScriptThread *t)
{
    u16 k = func_arm9_02049800(t);
    func_arm9_0203E950(t->children[k]);
}

/* 0x02043EEC */
void func_arm9_02043EEC(ScriptThread *t)
{
    u16 k = func_arm9_02049800(t);
    func_arm9_0203EBC4(t->children[k]);
}

/* 0x02043F0C */
void func_arm9_02043F0C(ScriptThread *t)
{
    sub_0204d094(-1);
}

/* 0x02043F1C */
void func_arm9_02043F1C(ScriptThread *t)
{
    sub_0204d0a8(-1);
}

/* 0x02043F2C */
void func_arm9_02043F2C(ScriptThread *t)
{
    sub_0204d108(-1);
}

/* 0x02043F3C */
void func_arm9_02043F3C(ScriptThread *t)
{
    sub_0204d11c(-1);
}

/* 0x02043F4C: goes on when all flags of the list have their value; 02043FC8 when one has it */
void func_arm9_02043F4C(ScriptThread *t)
{
    s16 i;
    s16 n = t->pc[1];
    for (i = 0; i < n; i++) {
        u16 v = t->pc[i + 2];
        if (sub_0202eafc((s16)(v & 0x7fff)) != (v << 1) >> 16) {
            break;
        }
    }
    if (i == n) {
        t->pc += n + 2;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02043FC8 */
void func_arm9_02043FC8(ScriptThread *t)
{
    s16 i;
    s16 n = t->pc[1];
    for (i = 0; i < n; i++) {
        u16 v = t->pc[i + 2];
        if (sub_0202eafc((s16)(v & 0x7fff)) == (v << 1) >> 16) {
            break;
        }
    }
    if (i != n) {
        t->pc += n + 2;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02044048: the thread gets a sprite; x and y from 10000 to 12000 are places on the map, 11000 = 0 */
void func_arm9_02044048(ScriptThread *t)
{
    Split32 scrollX;
    Split32 scrollY;
    u16 number;
    u16 priority;
    u16 h;
    u16 v;
    s16 x;
    s16 y;

    number = func_arm9_02049800(t);
    x = func_arm9_02049800(t);
    y = func_arm9_02049800(t);
    priority = func_arm9_02049800(t);
    h = func_arm9_02049800(t);
    v = func_arm9_02049800(t);
    if ((t->flags & 0x20) == 0) {
        if (t->sprite != 0xffff) {
            sub_0207ac54(t->sprite);
        }
    }
    sub_0207ed64(&scrollX, &scrollY, 0, 0);
    if (x >= 10000 && x <= 12000) {
        x = x - scrollX.h.hi - 11000;
    }
    if (y >= 10000 && y <= 12000) {
        y = y - scrollY.h.hi - 11000;
    }
    t->flags &= ~0x20;
    t->flags |= 0x400;
    t->sprite = sub_0207a944(number, x, y, priority, 0);
    if (h != 0xffff) {
        sub_0207d320(t->sprite, h);
    }
    if (v != 0xffff) {
        sub_0207d260(t->sprite, v);
    }
    t->dx = 0;
    t->dy = 0;
}

/* 0x020441C4. ROM bug: takes away the flag 0x20 of the main screen instead of 0x40 */
void func_arm9_020441C4(ScriptThread *t)
{
    Split32 scrollX;
    Split32 scrollY;
    u16 number;
    u16 priority;
    u16 h;
    u16 v;
    s16 x;
    s16 y;

    number = func_arm9_02049800(t);
    x = func_arm9_02049800(t);
    y = func_arm9_02049800(t);
    priority = func_arm9_02049800(t);
    h = func_arm9_02049800(t);
    v = func_arm9_02049800(t);
    if ((t->flags & 0x40) == 0) {
        if (t->sprite2 != 0xffff) {
            sub_0207ad14(t->sprite2);
        }
    }
    sub_0207edac(&scrollX, &scrollY, 0, 0);
    if (x >= 10000 && x <= 12000) {
        x = x - scrollX.h.hi - 11000;
    }
    if (y >= 10000 && y <= 12000) {
        y = y - scrollY.h.hi - 11000;
    }
    t->flags &= ~0x20;
    t->sprite2 = sub_0207aaa8(number, x, y, priority, 0);
    if (h != 0xffff) {
        sub_0207d358(t->sprite2, h);
    }
    if (v != 0xffff) {
        sub_0207d298(t->sprite2, v);
    }
    t->dx = 0;
    t->dy = 0;
}

/* 0x02044334 */
void func_arm9_02044334(ScriptThread *t)
{
    Split32 scrollX;
    Split32 scrollY;
    s16 x;
    s16 y;

    x = func_arm9_02049800(t);
    y = func_arm9_02049800(t);
    if (t->sprite != 0xffff) {
        sub_0207ed64(&scrollX, &scrollY, 0, 0);
        if (x >= 10000 && x <= 12000) {
            x = x - scrollX.h.hi - 11000;
        }
        if (y >= 10000 && y <= 12000) {
            y = y - scrollY.h.hi - 11000;
        }
        sub_0207c37c(t->sprite, x, y);
        return;
    }
    if (t->sprite2 != 0xffff) {
        sub_0207edac(&scrollX, &scrollY, 0, 0);
        if (x >= 10000 && x <= 12000) {
            x = x - scrollX.h.hi - 11000;
        }
        if (y >= 10000 && y <= 12000) {
            y = y - scrollY.h.hi - 11000;
        }
        sub_0207c3c8(t->sprite2, x, y);
    }
}

/* 0x02044498 */
void func_arm9_02044498(ScriptThread *t)
{
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    if (t->sprite != 0xffff) {
        MapSprite *s = sub_0207c2f4(t->sprite);
        sub_0207c37c(t->sprite, s->x.h.hi + x, s->y.h.hi + y);
    }
    if (t->sprite2 != 0xffff) {
        MapSprite *s = sub_0207c338(t->sprite2);
        sub_0207c3c8(t->sprite2, s->x.h.hi + x, s->y.h.hi + y);
    }
}

/* 0x02044514 */
void func_arm9_02044514(ScriptThread *t)
{
    if (t->sprite != 0xffff) {
        sub_0207ac54(t->sprite);
        t->sprite = 0xffff;
    }
    if (t->sprite2 != 0xffff) {
        sub_0207ad14(t->sprite2);
        t->sprite2 = 0xffff;
    }
    t->flags &= ~0x308;
}

/* 0x02044568. ROM bug: the loop takes the points 0 and 1 instead of 1 and 2: point 0 has no value yet, point 2 stays as
   it is */
void func_arm9_02044568(ScriptThread *t)
{
    Split32 scrollX;
    Split32 scrollY;
    s16 p[6][2];
    s32 kind;
    MapSprite *s;
    s32 i;

    p[1][0] = func_arm9_02049800(t);
    p[1][1] = func_arm9_02049800(t);
    p[2][0] = func_arm9_02049800(t);
    p[2][1] = func_arm9_02049800(t);
    kind = func_arm9_02049800(t);
    if (t->sprite != 0xffff) {
        sub_0207ed64(&scrollX, &scrollY, 0, 0);
        s = sub_0207c2f4(t->sprite);
    } else {
        if (t->sprite2 == 0xffff) {
            return;
        }
        sub_0207edac(&scrollX, &scrollY, 0, 0);
        s = sub_0207c338(t->sprite2);
    }
    for (i = 0; i < 2; i++) {
        if (p[i][0] >= 10000 && p[i][0] <= 12000) {
            p[i][0] = p[i][0] - scrollX.h.hi - 11000;
        }
        if (p[i][1] >= 10000 && p[i][1] <= 12000) {
            p[i][1] = p[i][1] - scrollY.h.hi - 11000;
        }
    }
    p[0][0] = s->x.h.hi;
    p[0][1] = s->y.h.hi;
    if (kind & 0x100) {
        p[1][0] += s->x.h.hi;
        p[1][1] += s->y.h.hi;
    }
    if (kind & 0x200) {
        p[2][0] += s->x.h.hi;
        p[2][1] += s->y.h.hi;
    }
    sub_0202bdec(kind & 0xff, p[0], &t->path);
    t->flags |= 0xc;
    func_arm9_0203EC50(t);
}

/* 0x0204470C */
void func_arm9_0204470C(ScriptThread *t)
{
    u16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    if (t->sprite != 0xffff) {
        sub_0207c034(t->sprite, a, b);
    }
    if (t->sprite2 != 0xffff) {
        sub_0207c078(t->sprite2, a, b);
    }
}

/* 0x0204476C: waits until the sprite has shown its pictures as often as wanted */
void func_arm9_0204476C(ScriptThread *t)
{
    MapSprite *s;
    if (t->sprite != 0xffff) {
        s = sub_0207c2f4(t->sprite);
    } else if (t->sprite2 == 0xffff) {
        s = 0;
    } else {
        s = sub_0207c338(t->sprite2);
    }
    if (s != 0 && s->unk34 != -1) {
        if (s->unk34 > s->unk36) {
            t->pc -= 1;
            func_arm9_0203EC50(t);
        }
    }
}

/* 0x020447DC */
void func_arm9_020447DC(ScriptThread *t)
{
    u16 v = func_arm9_02049800(t);
    if (t->sprite != 0xffff) {
        sub_0207d320(t->sprite, v);
    }
    if (t->sprite2 != 0xffff) {
        sub_0207d358(t->sprite2, v);
    }
}

/* 0x02044828 */
void func_arm9_02044828(ScriptThread *t)
{
    if (t->sprite == 0xffff) {
        return;
    }
    t->pc -= 1;
    func_arm9_0203EC50(t);
}

/* 0x02044854 */
void func_arm9_02044854(ScriptThread *t)
{
    t->sprite = 0xffff;
    t->sprite2 = 0xffff;
}

/* 0x02044868. ROM bug: the task gets no memory for its texts and no function for its end, so nothing lets the thread go on */
void func_arm9_02044868(ScriptThread *t)
{
    QuestionTask *o = sub_02082320(func_arm9_02044A68, 0x107);
    s16 who;
    s16 part;
    DigimonData *mon;

    o->state = 0;
    who = func_arm9_02049800(t);
    part = func_arm9_02049800(t);
    mon = sub_02032b4c(who);
    o->unk24 = mon->unk1D * 6 + part / 10;
    o->number[0] = func_arm9_02049800(t);
    o->number[1] = func_arm9_02049800(t);
    o->number[2] = func_arm9_02049800(t);
    o->kind = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02044918 */
void func_arm9_02044918(ScriptThread *t)
{
    QuestionTask *o;

    sub_020537a0(0x15);
    sub_0202ea00(0xc27);
    if (sub_0202eafc(0xc2a) != 0) {
        t->pc -= 1;
    } else {
        o = sub_02082320(func_arm9_02044A68, 0x107);
        o->onEnd = func_arm9_02044B50;
        o->state = 0;
        o->number[0] = func_arm9_02049800(t);
        o->number[1] = func_arm9_02049800(t);
        o->number[2] = func_arm9_02049800(t);
        o->thread = t->index;
        o->text[0] = HeapAlloc(0x100, 4);
        o->text[1] = HeapAlloc(0x100, 4);
        func_arm9_0203E950(t->index);
    }
    func_arm9_0203EC50(t);
}

/* 0x02044A68 */
void func_arm9_02044A68(void)
{
    QuestionTask *o = sub_0208245c();

    switch (o->state) {
    case 0:
        sub_0203d390(o->number[0] / 100 + 0x22);
        sub_0203d424(o->number[0] % 100, o->text[0]);
        sub_0203d390(o->number[1] / 100 + 0x22);
        sub_0203d424(o->number[1] % 100, o->text[1]);
        sub_0202d01c(o->number[2], o->text[0], o->text[1]);
        o->state = 300;
        break;
    case 300:
        if (sub_0202d05c() == -1) {
            return;
        }
        sub_020823d8(o);
        break;
    }
}

/* 0x02044B50: the answer goes to the variable 0x8013, 9999 becomes -1 */
void func_arm9_02044B50(void)
{
    QuestionTask *o = sub_0208245c();
    s32 answer = sub_0202d05c();
    HeapFree(o->text[0]);
    HeapFree(o->text[1]);
    if (answer == 9999) {
        answer = -1;
    }
    func_arm9_0203E8EC((s16)0x8013, answer);
    func_arm9_0203EBC4(o->thread);
    sub_020537b4(0x15);
}

/* 0x02044BE0 */
void func_arm9_02044BE0(ScriptThread *t)
{
    QuestionTask *o;

    sub_020537a0(0x15);
    sub_0202ea00(0xc27);
    if (sub_0202eafc(0xc2a) != 0) {
        t->pc -= 1;
    } else {
        o = sub_02082320(func_arm9_02044C9C, 0x107);
        o->onEnd = func_arm9_02044E64;
        o->state = 0;
        o->number[0] = func_arm9_02049800(t);
        o->number[1] = func_arm9_02049800(t);
        o->number[2] = func_arm9_02049800(t);
        o->kind = func_arm9_02049800(t);
        o->thread = t->index;
        func_arm9_0203E950(t->index);
    }
    func_arm9_0203EC50(t);
}

/* 0x02044C9C */
void func_arm9_02044C9C(void)
{
    QuestionTask *o = sub_0208245c();

    switch (o->state) {
    case 0:
        sub_0203d43c();
        if (o->number[0] == -1) {
            o->text[0] = 0;
        } else {
            o->text[0] = sub_0204a05c(0x200);
            sub_0203d390(o->number[0] / 100 + 0x22);
            sub_0203d424(o->number[0] % 100, o->text[0]);
        }
        if (o->number[1] == -1) {
            o->text[1] = 0;
        } else {
            o->text[1] = sub_0204a05c(0x200);
            sub_0203d390(o->number[1] / 100 + 0x22);
            sub_0203d424(o->number[1] % 100, o->text[1]);
        }
        if (o->number[2] == -1) {
            o->text[2] = 0;
        } else {
            o->text[2] = sub_0204a05c(0x200);
            sub_0203d390(o->number[2] / 100 + 0x22);
            sub_0203d424(o->number[2] % 100, o->text[2]);
        }
        sub_0202d068(o->kind, o->text[0], o->text[1], o->text[2], 0xe, 0xf, 0xf);
        o->state = 300;
        break;
    case 300:
        if (sub_0202de1c() != -1) {
            sub_020823d8(o);
        }
        break;
    }
}

/* 0x02044E64 */
void func_arm9_02044E64(void)
{
    QuestionTask *o = sub_0208245c();
    s32 answer = sub_0202de1c();
    if (answer == 9999) {
        answer = -1;
    }
    func_arm9_0203E8EC((s16)0x8013, answer);
    func_arm9_0203EBC4(o->thread);
    sub_0203d524();
    sub_020537b4(0x15);
}

/* 0x02044EB0 */
void func_arm9_02044EB0(ScriptThread *t)
{
    s16 v = func_arm9_02049800(t);
    ScriptTask *o = func_arm9_0203E4F4();
    if (D_0218A4A0.task == -1 && o->unk2C == 0) {
        sub_0202a610(3);
        func_ov06_02286BD8(v);
        func_arm9_0203E534();
        func_arm9_0203EC50(t);
    }
}

/* 0x02044F04 */
void func_arm9_02044F04(ScriptThread *t)
{
    if (sub_0202eafc(0xbbd) != 0) {
        sub_0202ea00(0xbbb);
        t->pc -= 1;
    } else {
        func_ov06_02286C44();
        func_arm9_0203E960(t->index, 0x10);
    }
    func_arm9_0203EC50(t);
}

/* 0x02044F5C */
void func_arm9_02044F5C(ScriptThread *t)
{
}

/* 0x02044F60 */
void func_arm9_02044F60(ScriptThread *t)
{
}

/* 0x02044F64 */
void func_arm9_02044F64(ScriptThread *t)
{
    func_arm9_02049800(t);
}

/* 0x02044F70 */
void func_arm9_02044F70(ScriptThread *t)
{
    func_arm9_0203E8EC((s16)0x8021, sub_020cd184());
}

/* 0x02044F90 */
void func_arm9_02044F90(ScriptThread *t)
{
    sub_020660fc(func_arm9_02049800(t), 0x421);
}

/* 0x02044FA8 */
void func_arm9_02044FA8(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066194(i, 0x421);
}

/* 0x02044FDC */
void func_arm9_02044FDC(ScriptThread *t)
{
    sub_0206622c(func_arm9_02049800(t));
}

/* 0x02044FEC */
void func_arm9_02044FEC(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_020662a4(i);
}

/* 0x02045018 */
void func_arm9_02045018(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    u16 v = func_arm9_02049800(t);
    sub_020660fc(i, v);
}

/* 0x02045044 */
void func_arm9_02045044(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    s16 v = func_arm9_02049800(t);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    sub_02066194(i, v);
}

/* 0x02045088 */
void func_arm9_02045088(ScriptThread *t)
{
    WaitTask *o = sub_02082320(func_arm9_020450BC, 0x107);
    o->state = 0;
    o->wait = 0;
    func_arm9_0203EC50(t);
}

/* 0x020450BC */
void func_arm9_020450BC(void)
{
    WaitTask *o = sub_0208245c();
    if (o->wait > 0) {
        o->wait--;
        return;
    }
    switch (o->state) {
    case 0:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->wait = 32;
        o->state++;
        return;
    case 1:
        func_022036C8();
        sub_020664ac();
        o->state++;
        return;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02061c68();
        sub_02061c88();
        sub_02060524();
        func_ov00_021FEE9C();
        func_02200C94();
        o->state++;
        return;
    case 3:
        sub_020d1470();
        o->state++;
        return;
    case 4:
        if (sub_020d14bc() == 1) {
            o->state = 10000;
        }
        return;
    case 10000:
        func_arm9_0203E50C();
        o->state++;
        return;
    case 10001:
        sub_0202eb88(2);
        func_ov00_022036F4();
        sub_0202e088(0, 0, 4);
        o->wait = 32;
        o->state++;
        return;
    case 10002:
        func_ov00_022034D0();
        func_arm9_0203E8EC((s16)0x8012, 1);
        sub_020823d8(o);
        return;
    }
}

/* 0x02045248 */
void func_arm9_02045248(ScriptThread *t)
{
    func_arm9_0203E8EC((s16)0x8012, 0x13);
    func_arm9_0203E8EC((s16)0x8020, 3);
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02045288 */
void func_arm9_02045288(ScriptThread *t)
{
    func_arm9_0203E8EC((s16)0x8012, 0x13);
    func_arm9_0203E8EC((s16)0x8020, 0xd);
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x020452C8 */
void func_arm9_020452C8(ScriptThread *t)
{
    MenuTask *o = sub_02082320(sub_02053abc, 0x118);
    func_arm9_0203E8EC((s16)0x801a, 0);
    func_arm9_0203E8EC((s16)0x801b, 0);
    o->state = 0;
    o->wait = 0;
}

/* 0x02045310 */
void func_arm9_02045310(void)
{
    MenuTask *o = sub_0208245c();

    if (o->wait > 0) {
        o->wait--;
        return;
    }
    switch (o->state) {
    case 0:
        func_arm9_0203E534();
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->wait = 32;
        o->state++;
        break;
    case 1:
        func_022036C8();
        sub_020664ac();
        o->state++;
        break;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        func_ov00_021FEE9C();
        func_02200C94();
        o->state = 300;
        break;
    case 300:
        sub_0202a610(10);
        func_ov12_022A4CA0();
        o->state++;
        break;
    case 301:
        if (func_ov12_022A5998() != 0) {
            o->state = 10000;
        }
        break;
    case 10000:
        func_arm9_0203E50C();
        o->state++;
        break;
    case 10001:
        func_ov00_022036F4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        o->wait = 32;
        o->state++;
        break;
    case 10002:
        func_arm9_0203E548();
        func_ov00_022034D0();
        func_arm9_0203E8EC((s16)0x8012, 1);
        sub_020823d8(o);
        break;
    }
}

/* 0x020454CC */
void func_arm9_020454CC(ScriptThread *t)
{
    MenuTask *o = sub_02082320(func_arm9_02045310, 0x103);
    o->state = 0;
    o->wait = 0;
}

/* 0x020454F4 */
void func_arm9_020454F4(ScriptThread *t)
{
}

/* 0x020454F8 */
void func_arm9_020454F8(ScriptThread *t)
{
    func_arm9_0203E8EC((s16)0x8012, 0x13);
    func_arm9_0203E8EC((s16)0x8020, 1);
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02045538 */
void func_arm9_02045538(ScriptThread *t)
{
    ScriptTask *task;
    MenuTask *o;

    func_arm9_02046680(t);
    task = func_arm9_0203E4F4();
    if (task->unk2C != 0) {
        return;
    }
    o = sub_02082320(sub_020537dc, 0x118);
    func_arm9_0203E8EC((s16)0x801a, 0);
    func_arm9_0203E8EC((s16)0x801b, 0);
    o->state = 0;
    o->wait = 0;
    sub_0202ea00(0xc4a);
}

/* 0x020455A0 */
void func_arm9_020455A0(ScriptThread *t)
{
    func_arm9_0203E8EC((s16)0x8012, 0x13);
    func_arm9_0203E8EC((s16)0x8020, 4);
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x020455E0 */
void func_arm9_020455E0(ScriptThread *t)
{
    if (func_arm9_0203E908((s16)0x801b) == 0) {
        t->pc += 1;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02045614 */
void func_arm9_02045614(ScriptThread *t)
{
    if (func_arm9_0203E908((s16)0x801b) == 1) {
        t->pc += 1;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02045648 */
void func_arm9_02045648(ScriptThread *t)
{
    s16 v = func_arm9_02049800(t);
    sub_02054854(v);
    if (v & 0x80) {
        sub_0202ea00(0xc41);
    }
}

/* 0x02045674 */
void func_arm9_02045674(ScriptThread *t)
{
    sub_0205488c(func_arm9_02049800(t));
}

/* 0x02045688 */
void func_arm9_02045688(ScriptThread *t)
{
    sub_020548ac(func_arm9_02049800(t));
}

/* 0x02045698 */
void func_arm9_02045698(ScriptThread *t)
{
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    s16 c = func_arm9_02049800(t);
    s16 d = func_arm9_02049800(t);
    s16 e = func_arm9_02049800(t);
    sub_020548cc(a, b, c, d, e);
}

/* 0x020456F8 */
void func_arm9_020456F8(ScriptThread *t)
{
    u8 bits = func_arm9_02049800(t);
    sub_02054914(bits | sub_02054924());
}

/* 0x02045718 */
void func_arm9_02045718(ScriptThread *t)
{
    sub_02033cac();
}

/* 0x02045724: the Digimon of the party and of the reserve keep this many percent of their health, at least 1 */
void func_arm9_02045724(ScriptThread *t)
{
    s16 percent = func_arm9_02049800(t);
    s16 i;
    DigimonData *mon;

    for (i = 0; i < 3; i++) {
        mon = sub_02032ae4(sub_02032eac(i));
        if (mon != 0) {
            mon->hp = mon->hp * percent / 100;
            if (mon->hp < 1) {
                mon->hp = 1;
            }
        }
        mon = sub_02032ae4(sub_02032efc(i));
        if (mon != 0) {
            mon->hp = mon->hp * percent / 100;
            if (mon->hp < 1) {
                mon->hp = 1;
            }
        }
    }
}

/* 0x020457C4: remembers the music; 020457DC plays it again */
void func_arm9_020457C4(ScriptThread *t)
{
    D_0214B002 = sub_0204bf88();
}

/* 0x020457DC */
void func_arm9_020457DC(ScriptThread *t)
{
    sub_0204becc(D_0214B002);
    func_arm9_0203E960(t->index, 8);
    func_arm9_0203EC50(t);
}

/* 0x02045810: where a character stands on the map */
void func_arm9_02045810(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    MapChar *c = sub_02062338(i);
    t->regs[x] = c->x.h.hi;
    t->regs[y] = c->y.h.hi;
}

/* 0x0204585C */
void func_arm9_0204585C(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    MapChar *c = sub_02062370(i);
    t->regs[x] = c->x.h.hi;
    t->regs[y] = c->y.h.hi;
}

/* 0x020458A8: where it stands on the screen */
void func_arm9_020458A8(ScriptThread *t)
{
    Split32 scrollX;
    Split32 scrollY;
    s16 i = func_arm9_02049800(t);
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    MapChar *c;

    sub_0207ed64(&scrollX, &scrollY, 0, 0);
    c = sub_02062338(i);
    t->regs[x] = c->x.h.hi - scrollX.h.hi;
    t->regs[y] = c->y.h.hi - scrollY.h.hi;
}

/* 0x02045920 */
void func_arm9_02045920(ScriptThread *t)
{
    Split32 scrollX;
    Split32 scrollY;
    s16 i = func_arm9_02049800(t);
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    MapChar *c;

    sub_0207edac(&scrollX, &scrollY, 0, 0);
    c = sub_02062370(i);
    t->regs[x] = c->x.h.hi - scrollX.h.hi;
    t->regs[y] = c->y.h.hi - scrollY.h.hi;
}

/* 0x02045998 */
void func_arm9_02045998(ScriptThread *t)
{
    SpeechTask *o = sub_02082320(func_arm9_020430F0, 0x107);
    MessageBox *box = sub_02082478(D_021699FC);
    s16 number = func_arm9_02049800(t);
    s16 who = func_arm9_02049800(t);
    DigimonData *mon = sub_02032b4c(who);

    o->name = who + 1510;
    o->face = sub_020306ec(mon->species);
    o->state = 0;
    o->wait = 0;
    o->color = 0;
    o->number = number;
    o->window = box->window;
    o->mode = box->mode;
    o->id = box->id;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203E8EC((s16)0x801d, 1);
    func_arm9_0203EC50(t);
}

/* 0x02045A5C */
void func_arm9_02045A5C(ScriptThread *t)
{
    MenuTask *o = sub_02082320(func_arm9_02045A94, 0x107);
    o->state = 0;
    o->wait = 0;
    func_arm9_0203E534();
    func_arm9_0203EC50(t);
}

/* 0x02045A94 */
void func_arm9_02045A94(void)
{
    MenuTask *o = sub_0208245c();

    if (o->wait > 0) {
        o->wait--;
        return;
    }
    switch (o->state) {
    case 0:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->state++;
        break;
    case 1:
        if (sub_0204cf44() != 0) {
            return;
        }
        func_022036C8();
        sub_020664ac();
        o->state++;
        break;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        func_ov00_021FEE9C();
        func_02200C94();
        o->state++;
        break;
    case 3:
        sub_02039204();
        o->state = 300;
        break;
    case 300:
        if (sub_02039210() == 0) {
            o->state = 10000;
        }
        break;
    case 10000:
        func_arm9_0203E50C();
        o->state++;
        break;
    case 10001:
        func_ov00_022036F4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        o->state++;
        break;
    case 10002:
        if (sub_0204cf44() != 0) {
            return;
        }
        func_arm9_0203E548();
        func_ov00_022034D0();
        func_arm9_0203E8EC((s16)0x8012, 1);
        sub_020823d8(o);
        break;
    }
}

/* 0x02045C34 */
void func_arm9_02045C34(ScriptThread *t)
{
    sub_020d9d24(func_arm9_02049800(t));
    func_arm9_0203E8EC((s16)0x8012, 0x13);
    func_arm9_0203E8EC((s16)0x8020, 2);
    func_arm9_0203EC50(t);
}

/* 0x02045C74 */
void func_arm9_02045C74(ScriptThread *t)
{
    MenuTask *o = sub_02082320(sub_020d9d34, 0x119);
    o->state = 0;
    o->wait = 0;
}

/* 0x02045C9C */
void func_arm9_02045C9C(ScriptThread *t)
{
    func_arm9_0203E8EC((s16)0x8012, 0x13);
    func_arm9_0203E8EC((s16)0x8020, 0x11);
    func_arm9_0203EC50(t);
}

/* 0x02045CD0 */
void func_arm9_02045CD0(ScriptThread *t)
{
    MenuTask *o = sub_02082320(sub_020cb790, 0x118);
    o->state = 0;
    o->wait = 0;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02045D14: a scene starts, the player can do nothing; 02045DE0 and 02045E34 end it */
void func_arm9_02045D14(ScriptThread *t)
{
    func_ov00_022049A0();
    if (func_arm9_0203E908((s16)0x8012) == 0x13) {
        func_arm9_0203E8EC((s16)0x8012, 2);
    }
    sub_0202ea00(0xc2c);
    sub_0202ea00(0xc2d);
    sub_0202ea00(0xc21);
    sub_02066cc4(1);
    sub_02066cc4(2);
    sub_02066cc4(3);
    sub_0202ea00(0xc27);
    if (sub_0202eafc(0xc2a) != 0) {
        t->pc -= 1;
        func_arm9_0203EC50(t);
        return;
    }
    sub_02066d60(0);
    sub_02066cc4(1);
    sub_02066cc4(2);
    sub_02066cc4(3);
    sub_0203d43c();
    sub_0203db5c();
}

/* 0x02045DE0 */
void func_arm9_02045DE0(ScriptThread *t)
{
    func_ov00_02204954();
    sub_0202ea98(0xc2c);
    sub_0202ea98(0xc2d);
    sub_0202ea98(0xc21);
    sub_02066d14(0);
    sub_02066c94(1);
    sub_02066c94(2);
    sub_02066c94(3);
    sub_0203d524();
}

/* 0x02045E34 */
void func_arm9_02045E34(ScriptThread *t)
{
    func_ov00_02204968();
    sub_0202ea98(0xc2c);
    sub_0202ea98(0xc2d);
    sub_0202ea98(0xc21);
    sub_02066d24(0);
    sub_02066ca4(1);
    sub_02066ca4(2);
    sub_02066ca4(3);
    sub_0203d524();
}

/* 0x02045E88 */
void func_arm9_02045E88(ScriptThread *t)
{
    func_ov00_02204968();
    sub_0202ea98(0xc2c);
    sub_0202ea98(0xc2d);
    sub_0202ea98(0xc21);
    sub_02066d24(0);
    sub_02066ca4(1);
    sub_02066ca4(2);
    sub_02066ca4(3);
}

/* 0x02045ED8 */
void func_arm9_02045ED8(ScriptThread *t)
{
    s16 v = func_arm9_020497B0(t, (s16)t->pc[1]);
    if (g_021357C8.unk3A28 >= v) {
        t->pc += 2;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02045F18: goes on at another place of the script file when the flag has its value */
void func_arm9_02045F18(ScriptThread *t)
{
    u16 v = t->pc[2];
    if (sub_0202eafc((s16)(v & 0x7fff)) == (v << 1) >> 16) {
        t->pc = SCRIPT_AT(t->pc[0] + (t->pc[1] << 16));
    } else {
        t->pc += 3;
    }
}

/* 0x02045F80 */
void func_arm9_02045F80(ScriptThread *t)
{
    s32 script = func_arm9_02049880(t);
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    if (a != b) {
        return;
    }
    func_arm9_020479AC(t, script);
}

/* 0x02045FBC */
void func_arm9_02045FBC(ScriptThread *t)
{
    s16 a;
    s16 b;
    s16 c;

    sub_0202ea00(0xc27);
    if (sub_0202eafc(0xc2a) != 0) {
        t->pc -= 1;
    } else {
        a = func_arm9_02049800(t);
        b = func_arm9_02049800(t);
        c = (u16)func_arm9_02049800(t);
        sub_0202a610(15);
        func_ov15_022A4EB4(t->index, c, a, b);
    }
    func_arm9_0203EC50(t);
}

/* 0x02046054 */
void func_arm9_02046054(ScriptThread *t)
{
    u16 v = func_arm9_02049800(t);
    sub_0202a610(15);
    func_ov15_022A5690(t->index, v);
    func_arm9_0203EC50(t);
}

/* 0x0204608C */
void func_arm9_0204608C(ScriptThread *t)
{
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    u16 c = func_arm9_02049800(t);
    sub_0202a610(15);
    func_ov15_022A56DC(t->index, a, b, c);
    func_arm9_0203EC50(t);
}

/* 0x020460E4 */
void func_arm9_020460E4(ScriptThread *t)
{
    u16 v = func_arm9_02049800(t);
    sub_020338c4(v);
}

/* 0x020460FC */
void func_arm9_020460FC(ScriptThread *t)
{
    sub_02033268();
}

/* 0x02046108 */
void func_arm9_02046108(ScriptThread *t)
{
    sub_02033918(func_arm9_02049880(t));
}

/* 0x02046118 */
void func_arm9_02046118(ScriptThread *t)
{
    s32 v = func_arm9_02049864(t, 1);
    if (v <= sub_02033948()) {
        t->pc += 3;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02046150 */
void func_arm9_02046150(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    DigimonData *mon = sub_02032b4c(func_arm9_02049800(t));
    t->regs[i] = sub_02030528(mon->id);
}

/* 0x02046180 */
void func_arm9_02046180(ScriptThread *t)
{
    LevelTask *o = sub_02082320(func_arm9_02046280, 0x127);
    o->bit = 1;
    o->screens = func_arm9_02049800(t);
    o->level = func_arm9_02049800(t);
    o->step = func_arm9_02049800(t);
    o->set = (void (*)(s16, s16))sub_0202e268;
    sub_0202e268(o->screens, o->level);
    D_0214B000 |= o->bit;
}

/* 0x02046200 */
void func_arm9_02046200(ScriptThread *t)
{
    LevelTask *o = sub_02082320(func_arm9_02046280, 0x127);
    o->bit = 2;
    o->screens = func_arm9_02049800(t);
    o->level = func_arm9_02049800(t);
    o->step = func_arm9_02049800(t);
    o->set = (void (*)(s16, s16))sub_0202e298;
    sub_0202e298(o->screens, o->level);
    D_0214B000 |= o->bit;
}

/* 0x02046280 */
void func_arm9_02046280(void)
{
    LevelTask *o = sub_0208245c();
    o->level += o->step;
    o->set(o->screens, o->level);
    if (o->level >= 0 && o->level <= 100) {
        return;
    }
    D_0214B000 &= ~o->bit;
    sub_020823d8(o);
}

/* 0x020462E8 */
void func_arm9_020462E8(ScriptThread *t)
{
    if ((D_0214B000 & 1) == 0) {
        return;
    }
    t->pc -= 1;
    func_arm9_0203EC50(t);
}

/* 0x02046314 */
void func_arm9_02046314(ScriptThread *t)
{
    if ((D_0214B000 & 2) == 0) {
        return;
    }
    t->pc -= 1;
    func_arm9_0203EC50(t);
}

/* 0x02046340 */
void func_arm9_02046340(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    s16 flags = func_arm9_02049800(t);
    sub_020618f0(i, flags);
}

/* 0x02046368 */
void func_arm9_02046368(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    s16 flags = func_arm9_02049800(t);
    sub_02061924(i, flags);
}

/* 0x02046390. ROM bug: the second half works on the sprite of the sub screen but hands over the one of the main screen */
void func_arm9_02046390(ScriptThread *t)
{
    s16 on = func_arm9_02049800(t);
    if (t->sprite != 0xffff) {
        if (on == 1) {
            sub_0207d47c(t->sprite);
        } else {
            sub_0207d4e4(t->sprite);
        }
    }
    if (t->sprite2 != 0xffff) {
        if (on == 1) {
            sub_0207d4b0(t->sprite);
        } else {
            sub_0207d518(t->sprite);
        }
    }
}

/* 0x020463F4: the sprite stays at its place on the map (-1), goes with a character, or neither (-2) */
void func_arm9_020463F4(ScriptThread *t)
{
    Split32 scrollX;
    Split32 scrollY;
    s16 target;
    MapSprite *s;
    MapChar *c;

    target = func_arm9_02049800(t);
    if (t->sprite != 0xffff) {
        sub_0207ed64(&scrollX, &scrollY, 0, 0);
        s = sub_0207c2f4(t->sprite);
        c = sub_02062338(target);
    } else {
        if (t->sprite2 == 0xffff) {
            return;
        }
        sub_0207edac(&scrollX, &scrollY, 0, 0);
        s = sub_0207c338(t->sprite2);
        c = sub_02062370(target);
    }
    t->flags &= ~0x300;
    if (target == -2) {
        return;
    }
    if (target == -1) {
        t->dx = scrollX.h.hi + s->x.h.hi;
        t->dy = scrollY.h.hi + s->y.h.hi;
        t->flags |= 0x100;
        return;
    }
    if (c == 0) {
        return;
    }
    t->target = target;
    t->dx = scrollX.h.hi + s->x.h.hi - c->x.h.hi;
    t->dy = scrollY.h.hi + s->y.h.hi - c->y.h.hi;
    t->flags |= 0x200;
}

/* 0x02046530 */
void func_arm9_02046530(ScriptThread *t)
{
    s16 id = func_arm9_02049800(t);
    s16 k = func_ov00_021FAC88();
    s16 x;
    s16 y;
    struct Quest *q;
    s32 script;

    sub_020cb6bc(id, &x, &y, 0, 0);
    if (k != -1) {
        q = func_ov00_021FA95C(k);
        if (id == q->unk3) {
            x = q->unk0;
            y = q->unk2;
        }
    }
    script = func_arm9_0203E5B4(x);
    func_ov00_022036B0(script);
    func_arm9_020479AC(t, script);
    func_arm9_0203E8EC((s16)0x800d, y);
}

/* 0x020465CC */
void func_arm9_020465CC(ScriptThread *t)
{
    s16 i = func_arm9_02049800(t);
    struct Quest *q = func_ov00_021FA95C(i);
    func_ov00_021FA9A8(i, q->unk32 - 0xffff);
}

/* 0x020465F8 */
void func_arm9_020465F8(ScriptThread *t)
{
    func_ov00_021FABAC();
}

/* 0x02046604 */
void func_arm9_02046604(ScriptThread *t)
{
    ScriptTask *o = func_arm9_0203E4F4();
    switch (o->unk2C) {
    case 0:
        sub_020e6dcc();
        t->pc -= 1;
        o->unk2C++;
        func_arm9_0203EC50(t);
        break;
    case 1:
        if (sub_020e6e14() == 1) {
            o->unk2C = 500;
        } else {
            t->pc -= 1;
        }
        func_arm9_0203EC50(t);
        break;
    case 500:
        break;
    }
}

/* 0x02046680 */
void func_arm9_02046680(ScriptThread *t)
{
    ScriptTask *o = func_arm9_0203E4F4();
    if (o->unk2C == 0) {
        return;
    }
    switch (o->unk2C) {
    case 500:
        sub_020e6e50();
        t->pc -= 1;
        o->unk2C++;
        func_arm9_0203EC50(t);
        break;
    case 501:
        if (sub_020e6e68() == 1) {
            o->unk2C = 0;
        } else {
            t->pc -= 1;
        }
        func_arm9_0203EC50(t);
        break;
    }
}

/* 0x02046708 */
void func_arm9_02046708(ScriptThread *t)
{
    ScriptTask *o = func_arm9_0203E4F4();
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    s32 id = sub_020e05b8(a, 0xf, b);
    if (b & 1) {
        o->unk24 = id;
    } else {
        o->unk28 = id;
    }
    func_arm9_0203E960(t->index, 1);
    func_arm9_0203EC50(t);
}

/* 0x0204676C */
void func_arm9_0204676C(ScriptThread *t)
{
    ScriptTask *o = func_arm9_0203E4F4();
    if (o->unk24 != 0) {
        sub_020e0a40(o->unk24);
        o->unk24 = 0;
    }
    if (o->unk28 != 0) {
        sub_020e0a40(o->unk28);
        o->unk28 = 0;
    }
}

/* 0x020467AC */
void func_arm9_020467AC(ScriptThread *t)
{
    ScriptTask *o = func_arm9_0203E4F4();
    if (sub_020e0a18(o->unk24) != 0 && sub_020e0a18(o->unk28) != 0) {
        return;
    }
    t->pc -= 1;
    func_arm9_0203EC50(t);
}

/* 0x020467F4 */
void func_arm9_020467F4(ScriptThread *t)
{
    sub_02049bc8(func_arm9_02049800(t));
}

/* 0x02046808 */
void func_arm9_02046808(ScriptThread *t)
{
    sub_02049c0c(func_arm9_02049800(t));
}

/* 0x0204681C */
void func_arm9_0204681C(ScriptThread *t)
{
    NoticeTask *o = sub_02082320(func_arm9_020468B8, 0x107);
    o->state = 0;
    o->unk68 = func_arm9_02049800(t);
    o->unk6A = func_arm9_02049800(t);
    o->kind = func_arm9_02049800(t);
    o->thread = t->index;
    sub_0202ea00(0xc27);
    if (sub_0202eafc(0xc2a) != 0) {
        t->pc -= 4;
    } else {
        func_arm9_0203E950(t->index);
    }
    func_arm9_0203EC50(t);
}

/* 0x020468B8 */
void func_arm9_020468B8(void)
{
    NoticeTask *o = sub_0208245c();
    u16 kind;

    switch (o->state) {
    case 0:
        if (o->kind == 0) {
            kind = 0;
        } else {
            kind = 2;
        }
        sub_0202c1a8(o->unk68, o->unk6A, -1, 0xc, 4, kind);
        o->state = 300;
        break;
    case 300:
        switch (sub_0202cbc4()) {
        case -1:
            break;
        case 0:
            func_arm9_0203E8EC((s16)0x801f, 0);
            o->state = 10000;
            break;
        case 1:
        case 9999:
            func_arm9_0203E8EC((s16)0x801f, 1);
            o->state = 10000;
            break;
        }
        break;
    case 10000:
        func_arm9_0203EBC4(o->thread);
        sub_020823d8(o);
        break;
    }
}

/* 0x020469E0 */
void func_arm9_020469E0(ScriptThread *t)
{
    sub_0202cb34();
}

/* 0x020469EC */
void func_arm9_020469EC(ScriptThread *t)
{
    sub_020df9c0(t->index);
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02046A14: shows the name of the place when it is another one than the last time */
void func_arm9_02046A14(ScriptThread *t)
{
    ScriptTask *o = func_arm9_0203E4F4();
    u8 place = D_02100F4C[g_021357C8.map.unk0 - 0xec];
    if (o->unk38 == place) {
        return;
    }
    o->unk38 = place;
    sub_020e0238(t->index, g_021357C8.map.unk0);
    func_arm9_0203EC50(t);
}

/* 0x02046A64 */
void func_arm9_02046A64(ScriptThread *t)
{
    if (sub_02034664() != 0) {
        sub_0202a610(11);
        func_ov13_022A9FC4(t->index);
        func_arm9_0203E950(t->index);
        func_arm9_0203EC50(t);
    } else {
        sub_020344e4();
    }
}

/* 0x02046AAC */
void func_arm9_02046AAC(ScriptThread *t)
{
    ScriptTask *o;

    if (sub_0202eafc(0xc4c) == 0) {
        return;
    }
    o = func_arm9_0203E4F4();
    sub_0202a610(11);
    func_ov13_022A9E74(t->index, o->unk5C);
    sub_0202ea98(0xc4c);
    o->unk5C = 0xffff;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02046B14 */
void func_arm9_02046B14(ScriptThread *t)
{
    sub_02049a40();
}

/* 0x02046B20 */
void func_arm9_02046B20(ScriptThread *t)
{
    s16 v = func_arm9_020497B0(t, (s16)t->pc[1]);
    if (v == func_ov00_021FAC88()) {
        t->pc += 2;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02046B5C */
void func_arm9_02046B5C(ScriptThread *t)
{
    struct Quest *q = func_ov00_021FA95C(func_ov00_021FAC88());
    if (q != 0 && sub_0202eafc(q->flag28) != 0 && sub_0202eafc(q->flag2A) == 0
        && func_arm9_0203E908((s16)0x801d) == 0) {
        sub_0202ea00(q->flag2A);
        t->pc += 1;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02046BD4 */
void func_arm9_02046BD4(ScriptThread *t)
{
    struct Quest *q = func_ov00_021FA95C(func_ov00_021FAC88());
    if (q != 0 && sub_0202eafc(q->flag2A) != 0 && sub_0202eafc(q->flag2C) == 0
        && func_arm9_0203E908((s16)0x801d) == 0) {
        t->pc += 1;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02046C44 */
void func_arm9_02046C44(ScriptThread *t)
{
    struct Quest *q = func_ov00_021FA95C(func_ov00_021FAC88());
    if (q != 0 && sub_0202eafc(q->flag2C) != 0 && sub_0202eafc(q->flag30) == 0
        && func_arm9_0203E908((s16)0x801d) == 0) {
        sub_0202ea00(q->flag2E);
        t->pc += 1;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02046CBC: only steps over its argument */
void func_arm9_02046CBC(ScriptThread *t)
{
    func_arm9_02049800(t);
}

/* 0x02046CC8 */
void func_arm9_02046CC8(ScriptThread *t)
{
    func_ov00_02204B18();
}

/* 0x02046CD4 */
void func_arm9_02046CD4(ScriptThread *t)
{
    func_ov00_02204B30();
}

/* 0x02046CE0 */
void func_arm9_02046CE0(ScriptThread *t)
{
    SceneTask *o = sub_02082320(func_arm9_02046D28, 0x107);
    o->state = 0;
    o->wait = 0;
    o->kind = func_arm9_0203E908((s16)0x8013);
    func_arm9_0203EC50(t);
}

/* 0x02046D28 */
void func_arm9_02046D28(void)
{
    SceneTask *o = sub_0208245c();

    if (o->wait > 0) {
        o->wait--;
        return;
    }
    switch (o->state) {
    case 0:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->wait = 0x20;
        o->state++;
        break;
    case 1:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        func_022036C8();
        sub_020664ac();
        o->state++;
        break;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        func_ov00_021FEE9C();
        func_02200C94();
        o->state++;
        break;
    case 3:
        func_arm9_0203E534();
        sub_020e8b70(o->kind == 0);
        o->state = 500;
        break;
    case 500:
        if (sub_020e8bcc() != 0) {
            o->state = 10000;
        }
        break;
    case 10000:
        func_arm9_0203E50C();
        o->state++;
        break;
    case 10001:
        func_ov00_022036F4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        o->wait = 0x20;
        o->state++;
        break;
    case 10002:
        func_arm9_0203E548();
        func_ov00_022034D0();
        func_arm9_0203E8EC((s16)0x8012, 1);
        sub_020823d8(o);
        break;
    }
}

/* 0x02046EF4 */
void func_arm9_02046EF4(ScriptThread *t)
{
}

/* 0x02046EF8 */
void func_arm9_02046EF8(ScriptThread *t)
{
    MessageBox *box = sub_02082478(D_021699F0);
    s16 number = func_arm9_02049800(t);
    s16 name = func_arm9_02049800(t);
    SpeechTask *o = sub_02082320(func_arm9_02042F88, 0x107);

    o->state = 0;
    o->wait = 0;
    o->color = 0;
    o->number = number;
    o->name = name;
    o->face = sub_020306ec(name);
    o->window = box->window;
    o->mode = box->mode;
    o->id = box->id;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02046FA0 */
void func_arm9_02046FA0(ScriptThread *t)
{
    MessageBox *box = sub_02082478(D_021699FC);
    s16 number = func_arm9_02049800(t);
    s16 name = func_arm9_02049800(t);
    SpeechTask *o = sub_02082320(func_arm9_020430F0, 0x107);

    o->state = 0;
    o->wait = 0;
    o->color = 0;
    o->number = number;
    o->name = name;
    o->face = sub_020306ec(name);
    o->window = box->window;
    o->mode = box->mode;
    o->id = box->id;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02047048: the window of the main screen comes: 0 at once, 1 sliding, 2 with a blend, 3 at once */
void func_arm9_02047048(ScriptThread *t)
{
    SlideTask *o;
    s16 kind = func_arm9_02049800(t);

    if (D_0214AFF9 == -1) {
        return;
    }
    o = sub_02082320(func_arm9_02047168, 0x107);
    if (kind == 0) {
        o->state = 500;
    }
    if (kind == 1) {
        o->state = 600;
    }
    if (kind == 2) {
        o->state = 700;
    }
    if (kind == 3) {
        o->state = 800;
    }
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    sub_0204c1cc();
    sub_0204c1fc();
    func_arm9_0203EC50(t);
}

/* 0x020470D8 */
void func_arm9_020470D8(ScriptThread *t)
{
    SlideTask *o;
    s16 kind = func_arm9_02049800(t);

    if (D_0214AFFE == -1) {
        return;
    }
    o = sub_02082320(func_arm9_02047180, 0x107);
    if (kind == 0) {
        o->state = 500;
    }
    if (kind == 1) {
        o->state = 600;
    }
    if (kind == 2) {
        o->state = 700;
    }
    if (kind == 3) {
        o->state = 800;
    }
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    sub_0204c1e4();
    sub_0204c214();
    func_arm9_0203EC50(t);
}

/* 0x02047168 */
void func_arm9_02047168(void)
{
    func_arm9_02047198(sub_0208245c(), &D_0214AFF9);
}

/* 0x02047180 */
void func_arm9_02047180(void)
{
    func_arm9_02047198(sub_0208245c(), &D_0214AFFE);
}

/* 0x02047198 */
void func_arm9_02047198(SlideTask *o, s8 *window)
{
    MessageWindow *win = sub_0204fbdc(*window);

    switch (o->state) {
    case 500:
        sub_0204fbf8(*window, 0, 0);
        o->state = 10000;
        break;
    case 600:
        sub_0204fbf8(*window, 0, -0x18);
        o->state++;
        break;
    case 601:
        sub_0204fc2c(*window, 0, 0, 0, 4);
        o->state++;
        break;
    case 602:
        if (sub_0204fc64(*window) == 0) {
            o->state = 10000;
        }
        break;
    case 700:
        sub_0204fbf8(*window, 0, 0);
        if (win->flags & 1) {
            sub_02002860(REG_DB_BLDCNT_ADDR, 1, 0x3e, 10, 20);
        } else {
            sub_02002860(REG_BLDCNT_ADDR, 1, 0x3e, 10, 20);
        }
        o->state = 10000;
        break;
    case 800:
        sub_0204fbf8(*window, 0, 0);
        o->state = 10000;
        break;
    case 10000:
        func_arm9_0203EBC4(o->thread);
        sub_020823d8(o);
        break;
    }
}

/* 0x02047374: the window of the main screen goes */
void func_arm9_02047374(ScriptThread *t)
{
    SlideTask *o;
    s16 kind = func_arm9_02049800(t);

    if (D_0214AFF9 == -1) {
        return;
    }
    o = sub_02082320(func_arm9_02047484, 0x107);
    if (kind == 0) {
        o->state = 500;
    }
    if (kind == 1) {
        o->state = 600;
    }
    if (kind == 2) {
        o->state = 700;
    }
    if (kind == 3) {
        o->state = 800;
    }
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x020473FC */
void func_arm9_020473FC(ScriptThread *t)
{
    SlideTask *o;
    s16 kind = func_arm9_02049800(t);

    if (D_0214AFFE == -1) {
        return;
    }
    o = sub_02082320(func_arm9_020474A4, 0x107);
    if (kind == 0) {
        o->state = 500;
    }
    if (kind == 1) {
        o->state = 600;
    }
    if (kind == 2) {
        o->state = 700;
    }
    if (kind == 3) {
        o->state = 800;
    }
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02047484 */
void func_arm9_02047484(void)
{
    func_arm9_020474C4(sub_0208245c(), &D_0214AFF9, &D_0214AFF8);
}

/* 0x020474A4 */
void func_arm9_020474A4(void)
{
    func_arm9_020474C4(sub_0208245c(), &D_0214AFFE, &D_0214AFFC);
}

/* 0x020474C4 */
void func_arm9_020474C4(SlideTask *o, s8 *window, s8 *graphic)
{
    sub_0204fbdc(*window);
    switch (o->state) {
    case 500:
        sub_0204fbf8(*window, 0, 0x18);
        o->state = 10000;
        break;
    case 600:
        sub_0204fbf8(*window, 0, 0);
        o->state++;
        break;
    case 601:
        sub_0204fc2c(*window, 0, 0x18, 0, 4);
        o->state++;
        break;
    case 602:
        if (sub_0204fc64(*window) == 0) {
            o->state = 10000;
        }
        break;
    case 700:
        sub_0204fbf8(*window, 0, 0x18);
        o->state = 10000;
        break;
    case 800:
        sub_0204fbf8(*window, 0, 0x18);
        o->state = 10000;
        break;
    case 10000:
        sub_0204f384(*graphic);
        sub_0204f99c(*window);
        *graphic = -1;
        *window = -1;
        o->state++;
        break;
    case 10001:
        func_arm9_0203EBC4(o->thread);
        sub_020823d8(o);
        break;
    }
}

/* 0x02047694 */
void func_arm9_02047694(ScriptThread *t)
{
    WindowDesc desc;
    s16 graphic = func_arm9_02049800(t);

    sub_0204e82c(1, 0);
    if (D_0214AFF8 != -1) {
        sub_0204f384(D_0214AFF8);
    }
    if (D_0214AFF9 != -1) {
        sub_0204f99c(D_0214AFF9);
    }
    D_0214AFF8 = sub_0204e8d4(graphic, -1, 9);
    desc.unk0 = 2;
    desc.unk4 = 0;
    desc.unk8 = 0x18;
    desc.unkC = D_0214AFF8;
    desc.unk10 = 0x20;
    desc.unk14 = 0;
    desc.unk18 = 0x20;
    desc.unk1C = 0x18;
    desc.unk20 = 0;
    desc.unk22 = 0;
    desc.unk24 = 0xffff;
    desc.unk26 = 0xffff;
    desc.unk28 = 0xffff;
    desc.unk2C = 0;
    D_0214AFF9 = sub_0204f510(&desc);
}

/* 0x02047768 */
void func_arm9_02047768(ScriptThread *t)
{
    WindowDesc desc;
    s16 graphic = func_arm9_02049800(t);

    sub_0204e848(1, 0);
    if (D_0214AFFC != -1) {
        sub_0204f384(D_0214AFFC);
    }
    if (D_0214AFFE != -1) {
        sub_0204f99c(D_0214AFFE);
    }
    D_0214AFFC = sub_0204e95c(graphic, -1, 9);
    desc.unk0 = 3;
    desc.unk4 = 0;
    desc.unk8 = 0x18;
    desc.unkC = D_0214AFFC;
    desc.unk10 = 0x20;
    desc.unk14 = 0;
    desc.unk18 = 0x20;
    desc.unk1C = 0x18;
    desc.unk20 = 0;
    desc.unk22 = 0;
    desc.unk24 = 0xffff;
    desc.unk26 = 0xffff;
    desc.unk28 = 0xffff;
    desc.unk2C = 0;
    D_0214AFFE = sub_0204f510(&desc);
}

/* 0x0204783C */
void func_arm9_0204783C(ScriptThread *t)
{
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    s16 c = func_arm9_02049800(t);
    s16 d = func_arm9_02049800(t);
    s16 e = func_arm9_02049800(t);

    if (D_0214AFFF != -1) {
        sub_0204d030(D_0214AFFF);
    }
    D_0214AFFF = sub_0204d180(a, b, c, d, e);
}

/* 0x020478C4 */
void func_arm9_020478C4(ScriptThread *t)
{
    s16 a = func_arm9_02049800(t);
    s16 b = func_arm9_02049800(t);
    s16 c = func_arm9_02049800(t);
    s16 d = func_arm9_02049800(t);
    s16 e = func_arm9_02049800(t);

    if (D_0214AFFA != -1) {
        sub_0204d044(D_0214AFFA);
    }
    D_0214AFFA = sub_0204d1b0(a, b, c, d, e);
}

/* 0x0204794C */
void func_arm9_0204794C(ScriptThread *t)
{
    if (D_0214AFFF != -1) {
        sub_0204d030(D_0214AFFF);
    }
    D_0214AFFF = -1;
}

/* 0x0204797C */
void func_arm9_0204797C(ScriptThread *t)
{
    if (D_0214AFFA != -1) {
        sub_0204d044(D_0214AFFA);
    }
    D_0214AFFA = -1;
}

/* 0x020479AC: goes on at another place of the script file */
void func_arm9_020479AC(ScriptThread *t, s32 script)
{
    t->pc = SCRIPT_AT(script);
}

/* 0x020479C4 */
void func_arm9_020479C4(ScriptThread *t)
{
    s16 kind = func_arm9_02049800(t);
    SceneTask *o = sub_02082320(func_arm9_02047A04, 0x107);
    o->state = 0;
    o->wait = 0;
    o->kind = kind;
    func_arm9_0203EC50(t);
}

/* Menus that 02047A04 opens: start and "is it over" */
extern void (*D_0211DAB4[6])(void);
extern s32 (*D_0211DACC[6])(void);

/* 0x02047A04 */
void func_arm9_02047A04(void)
{
    SceneTask *o = sub_0208245c();

    if (o->wait > 0) {
        o->wait--;
        return;
    }
    switch (o->state) {
    case 0:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->wait = 0x20;
        o->state++;
        break;
    case 1:
        func_022036C8();
        sub_020664ac();
        o->state++;
        break;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02061c68();
        sub_02061c88();
        sub_02060524();
        func_ov00_021FEE9C();
        func_02200C94();
        o->state++;
        break;
    case 3:
        D_0211DAB4[o->kind]();
        o->state = 300;
        break;
    case 300:
        if (D_0211DACC[o->kind]() == 0) {
            return;
        }
        sub_0204c19c();
        sub_0204c1b4();
        o->state = 10000;
        break;
    case 10000:
        func_arm9_0203E50C();
        o->state++;
        break;
    case 10001:
        sub_0202eb88(1);
        sub_0202eb88(2);
        func_ov00_022036F4();
        if (sub_0202eafc(0xc39) == 0) {
            sub_0202e000(0, 0, 4);
            sub_0202e088(0, 0, 4);
        } else {
            sub_0204c114();
            sub_0204c158();
        }
        o->wait = 0x20;
        o->state++;
        break;
    case 10002:
        func_ov00_022034D0();
        func_arm9_0203E8EC((s16)0x8012, 1);
        sub_020823d8(o);
        break;
    }
}

/* 0x02047BFC */
void func_arm9_02047BFC(ScriptThread *t)
{
}

/* 0x02047C00 */
void func_arm9_02047C00(ScriptThread *t)
{
    if (sub_02049aa4() != 0) {
        t->pc += 1;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02047C2C */
void func_arm9_02047C2C(ScriptThread *t)
{
    sub_02058898(0, 0, 5, g_021357C8.name);
    sub_02058854();
    sub_020588d4(8, 0);
    func_arm9_0203E8EC((s16)0x8012, 0x13);
    func_arm9_0203E8EC((s16)0x8020, 0xe);
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02047C94 */
void func_arm9_02047C94(ScriptThread *t)
{
    ScriptTask *o = func_arm9_0203E4F4();
    sub_020cd308(sub_020cd158(func_arm9_0203E908((s16)0x8021)));
    sub_0201a154(o->text, 0xffff, 0x20);
    sub_02058898(3, 0, 8, o->text);
    sub_02058854();
    sub_020588d4(8, 0);
    func_arm9_0203E8EC((s16)0x8012, 0x13);
    func_arm9_0203E8EC((s16)0x8020, 0xe);
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02047D28 */
void func_arm9_02047D28(ScriptThread *t)
{
    sub_02058898(5, 0, 8, 0);
    sub_02058854();
    sub_020588d4(8, 0);
    func_arm9_0203E8EC((s16)0x8012, 0x13);
    func_arm9_0203E8EC((s16)0x8020, 0xe);
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02047D8C */
void func_arm9_02047D8C(ScriptThread *t)
{
    DigimonData *mon = sub_02032ae4(sub_020588e8());
    sub_02058898(1, 0, 8, mon->name);
    sub_02058854();
    sub_020588d4(8, 0);
    func_arm9_0203E8EC((s16)0x8012, 0x13);
    func_arm9_0203E8EC((s16)0x8020, 0xe);
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02047DF8 */
void func_arm9_02047DF8(ScriptThread *t)
{
    MenuTask *o = sub_02082320(sub_0205871c, 0x118);
    o->state = 0;
    o->wait = 0;
}

/* 0x02047E1C: loads an image to a background layer of the main screen */
void func_arm9_02047E1C(ScriptThread *t)
{
    BgLoad load;
    BgGraphics gfx;
    s16 image = func_arm9_02049800(t);
    s16 bg = func_arm9_02049800(t);
    s16 palette = func_arm9_02049800(t);

    sub_0204c19c();
    sub_0204a3fc(image, &gfx);
    load.firstTile = -1;
    load.bg = bg;
    load.palette = palette;
    load.paletteCount = sub_0207e2e4(gfx.paletteFile, gfx.palette) >> 4;
    load.x = 0;
    load.y = 0;
    load.w = 0x20;
    load.h = 0x20;
    load.srcX = 0;
    load.srcY = 0;
    load.colors = gfx.palette;
    load.chars = gfx.chars;
    load.screen = gfx.screen;
    sub_0204b12c(&load);
    t->image[bg] = load.firstTile;
    t->unk78[bg] = palette;
    t->unk7C[bg] = load.paletteCount;
}

/* 0x02047EE0: the same on the sub screen */
void func_arm9_02047EE0(ScriptThread *t)
{
    BgLoad load;
    BgGraphics gfx;
    s16 image = func_arm9_02049800(t);
    s16 bg = func_arm9_02049800(t);
    s16 palette = func_arm9_02049800(t);

    sub_0204c1b4();
    sub_0204a3fc(image, &gfx);
    load.firstTile = -1;
    load.bg = bg;
    load.palette = palette;
    load.paletteCount = sub_0207e2e4(gfx.paletteFile, gfx.palette) >> 4;
    load.x = 0;
    load.y = 0;
    load.w = 0x20;
    load.h = 0x20;
    load.srcX = 0;
    load.srcY = 0;
    load.colors = gfx.palette;
    load.chars = gfx.chars;
    load.screen = gfx.screen;
    sub_0204b158(&load);
    t->image[bg] = load.firstTile;
    t->unk78[bg] = palette;
    t->unk7C[bg] = load.paletteCount;
}

/* 0x02047FA4: the image of a layer of the main screen comes */
void func_arm9_02047FA4(ScriptThread *t)
{
    s16 kind = func_arm9_02049800(t);
    s16 bg = func_arm9_02049800(t);
    ImageTask *o = sub_02082320(func_arm9_0204810C, 0x127);

    if (kind == 0) {
        o->state = 500;
    }
    if (kind == 1) {
        o->state = 600;
    }
    if (kind == 2) {
        o->state = 700;
    }
    if (kind == 3) {
        o->state = 800;
    }
    if (kind == 9) {
        o->state = 1300;
    }
    o->bg = bg;
    o->image = t->image[bg];
    o->palette = t->unk78[bg];
    o->paletteCount = t->unk7C[bg];
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02048058: sub screen */
void func_arm9_02048058(ScriptThread *t)
{
    s16 kind = func_arm9_02049800(t);
    s16 bg = func_arm9_02049800(t);
    ImageTask *o = sub_02082320(func_arm9_02048300, 0x127);

    if (kind == 0) {
        o->state = 500;
    }
    if (kind == 1) {
        o->state = 600;
    }
    if (kind == 2) {
        o->state = 700;
    }
    if (kind == 3) {
        o->state = 800;
    }
    if (kind == 9) {
        o->state = 1300;
    }
    o->bg = bg;
    o->image = t->image[bg];
    o->palette = t->unk78[bg];
    o->paletteCount = t->unk7C[bg];
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x0204810C */
void func_arm9_0204810C(void)
{
    ImageTask *o = sub_0208245c();

    if (o->wait != 0) {
        o->wait--;
        return;
    }
    switch (o->state) {
    case 500:
        o->fade = sub_0204cca4(o->palette << 4, o->paletteCount << 4, 0, 1, 1);
        o->state = 1200;
        break;
    case 600:
        o->fade = sub_0204cca4(o->palette << 4, o->paletteCount << 4, 0x7fff, 1, 1);
        o->state = 1200;
        break;
    case 700:
        o->fade = sub_0204cca4(o->palette << 4, o->paletteCount << 4, 0x7fff, 0, 1);
        o->state = 1200;
        break;
    case 800:
        o->fade = sub_0204cca4(o->palette << 4, o->paletteCount << 4, 0x7fff, 0, 8);
        o->state = 1200;
        break;
    case 1200:
        sub_0204c1cc();
        o->state++;
        /* fall through */
    case 1201:
        if (sub_0204cf78(o->fade) != 1) {
            o->state = 10000;
        }
        break;
    case 1300:
        sub_0204c1cc();
        o->state = 10000;
        break;
    case 10000:
        func_arm9_0203EBC4(o->thread);
        sub_020823d8(o);
        break;
    }
}

/* 0x02048300 */
void func_arm9_02048300(void)
{
    ImageTask *o = sub_0208245c();

    if (o->wait != 0) {
        o->wait--;
        return;
    }
    switch (o->state) {
    case 500:
        o->fade = sub_0204cd00(o->palette << 4, o->paletteCount << 4, 0, 1, 1);
        o->state = 1200;
        break;
    case 600:
        o->fade = sub_0204cd00(o->palette << 4, o->paletteCount << 4, 0x7fff, 1, 1);
        o->state = 1200;
        break;
    case 700:
        o->fade = sub_0204cd00(o->palette << 4, o->paletteCount << 4, 0x7fff, 0, 1);
        o->state = 1200;
        break;
    case 800:
        o->fade = sub_0204cd00(o->palette << 4, o->paletteCount << 4, 0x7fff, 0, 8);
        o->state = 1200;
        break;
    case 1200:
        sub_0204c1e4();
        o->state++;
        /* fall through */
    case 1201:
        if (sub_0204cf8c(o->fade) != 1) {
            o->state = 10000;
        }
        break;
    case 1300:
        sub_0204c1e4();
        o->state = 10000;
        break;
    case 10000:
        func_arm9_0203EBC4(o->thread);
        sub_020823d8(o);
        break;
    }
}

/* 0x020484F4: the image of a layer of the main screen goes */
void func_arm9_020484F4(ScriptThread *t)
{
    s16 kind = func_arm9_02049800(t);
    s16 bg = func_arm9_02049800(t);
    ImageTask *o = sub_02082320(func_arm9_0204865C, 0x127);

    if (kind == 0) {
        o->state = 500;
    }
    if (kind == 1) {
        o->state = 600;
    }
    if (kind == 2) {
        o->state = 700;
    }
    if (kind == 3) {
        o->state = 800;
    }
    if (kind == 9) {
        o->state = 1300;
    }
    o->bg = bg;
    o->image = t->image[bg];
    o->palette = t->unk78[bg];
    o->paletteCount = t->unk7C[bg];
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x020485A8: sub screen */
void func_arm9_020485A8(ScriptThread *t)
{
    s16 kind = func_arm9_02049800(t);
    s16 bg = func_arm9_02049800(t);
    ImageTask *o = sub_02082320(func_arm9_0204882C, 0x127);

    if (kind == 0) {
        o->state = 500;
    }
    if (kind == 1) {
        o->state = 600;
    }
    if (kind == 2) {
        o->state = 700;
    }
    if (kind == 3) {
        o->state = 800;
    }
    if (kind == 9) {
        o->state = 1300;
    }
    o->bg = bg;
    o->image = t->image[bg];
    o->palette = t->unk78[bg];
    o->paletteCount = t->unk7C[bg];
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x0204865C */
void func_arm9_0204865C(void)
{
    ImageTask *o = sub_0208245c();

    if (o->wait != 0) {
        o->wait--;
        return;
    }
    switch (o->state) {
    case 500:
        o->fade = sub_0204cd5c(o->palette << 4, o->paletteCount << 4, 0, 1, 1);
        o->state = 1200;
        break;
    case 600:
        o->fade = sub_0204cd5c(o->palette << 4, o->paletteCount << 4, 0x7fff, 1, 1);
        o->state = 1200;
        break;
    case 700:
        o->fade = sub_0204cd5c(o->palette << 4, o->paletteCount << 4, 0x7fff, 0, 1);
        o->state = 1200;
        break;
    case 800:
        o->fade = sub_0204cd5c(o->palette << 4, o->paletteCount << 4, 0x7fff, 0, 8);
        o->state = 1200;
        break;
    case 1200:
        if (sub_0204cf78(o->fade) != 1) {
            o->state = 10000;
        }
        break;
    case 1300:
        o->state = 10000;
        break;
    case 10000:
        sub_0204b934(o->bg, o->image);
        func_arm9_0203EBC4(o->thread);
        sub_020823d8(o);
        break;
    }
}

/* 0x0204882C */
void func_arm9_0204882C(void)
{
    ImageTask *o = sub_0208245c();

    if (o->wait != 0) {
        o->wait--;
        return;
    }
    switch (o->state) {
    case 500:
        o->fade = sub_0204cdb4(o->palette << 4, o->paletteCount << 4, 0, 1, 1);
        o->state = 1200;
        break;
    case 600:
        o->fade = sub_0204cdb4(o->palette << 4, o->paletteCount << 4, 0x7fff, 1, 1);
        o->state = 1200;
        break;
    case 700:
        o->fade = sub_0204cdb4(o->palette << 4, o->paletteCount << 4, 0x7fff, 0, 1);
        o->state = 1200;
        break;
    case 800:
        o->fade = sub_0204cdb4(o->palette << 4, o->paletteCount << 4, 0x7fff, 0, 8);
        o->state = 1200;
        break;
    case 1200:
        if (sub_0204cf8c(o->fade) != 1) {
            o->state = 10000;
        }
        break;
    case 1300:
        o->state = 10000;
        break;
    case 10000:
        sub_0204b99c(o->bg, o->image);
        func_arm9_0203EBC4(o->thread);
        sub_020823d8(o);
        break;
    }
}

/* 0x020489FC */
void func_arm9_020489FC(ScriptThread *t)
{
    s16 bg = func_arm9_02049800(t);
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    sub_0204b62c(bg, x, y);
}

/* 0x02048A34 */
void func_arm9_02048A34(ScriptThread *t)
{
    s16 bg = func_arm9_02049800(t);
    s16 x = func_arm9_02049800(t);
    s16 y = func_arm9_02049800(t);
    sub_0204b64c(bg, x, y);
}

/* 0x02048A6C */
void func_arm9_02048A6C(ScriptThread *t)
{
    s16 x;
    s16 y;
    s16 bg = func_arm9_02049800(t);
    s16 dx = func_arm9_02049800(t);
    s16 dy = func_arm9_02049800(t);
    sub_0204b66c(bg, &x, &y);
    sub_0204b62c(bg, x + dx, y + dy);
}

/* 0x02048AD8 */
void func_arm9_02048AD8(ScriptThread *t)
{
    s16 x;
    s16 y;
    s16 bg = func_arm9_02049800(t);
    s16 dx = func_arm9_02049800(t);
    s16 dy = func_arm9_02049800(t);
    sub_0204b694(bg, &x, &y);
    sub_0204b64c(bg, x + dx, y + dy);
}

/* 0x02048B44: colors fade; the thread waits when it gives a register for the number of the fade */
void func_arm9_02048B44(ScriptThread *t)
{
    s16 start = func_arm9_02049800(t);
    s16 count = func_arm9_02049800(t);
    s16 color = func_arm9_02049800(t);
    s16 mode = func_arm9_02049800(t);
    s16 speed = func_arm9_02049800(t);
    s16 reg = func_arm9_02049800(t);
    s16 id = sub_0204cca4(start, count, color, mode, speed);
    if (reg != -1) {
        t->regs[reg] = id;
        func_arm9_0203E960(t->index, (mode << 5) / speed + 1);
    }
    func_arm9_0203EC50(t);
}

/* 0x02048BF8. The other three let the frame end in every case, this one only with a register */
void func_arm9_02048BF8(ScriptThread *t)
{
    s16 start = func_arm9_02049800(t);
    s16 count = func_arm9_02049800(t);
    s16 color = func_arm9_02049800(t);
    s16 mode = func_arm9_02049800(t);
    s16 speed = func_arm9_02049800(t);
    s16 reg = func_arm9_02049800(t);
    s16 id = sub_0204cd00(start, count, color, mode, speed);
    if (reg != -1) {
        t->regs[reg] = id;
        func_arm9_0203E960(t->index, (mode << 5) / speed + 1);
        func_arm9_0203EC50(t);
    }
}

/* 0x02048CAC */
void func_arm9_02048CAC(ScriptThread *t)
{
    s16 start = func_arm9_02049800(t);
    s16 count = func_arm9_02049800(t);
    s16 color = func_arm9_02049800(t);
    s16 mode = func_arm9_02049800(t);
    s16 speed = func_arm9_02049800(t);
    s16 reg = func_arm9_02049800(t);
    s16 id = sub_0204cd5c(start, count, color, mode, speed);
    if (reg != -1) {
        t->regs[reg] = id;
        func_arm9_0203E960(t->index, (mode << 5) / speed + 1);
    }
    func_arm9_0203EC50(t);
}

/* 0x02048D60 */
void func_arm9_02048D60(ScriptThread *t)
{
    s16 start = func_arm9_02049800(t);
    s16 count = func_arm9_02049800(t);
    s16 color = func_arm9_02049800(t);
    s16 mode = func_arm9_02049800(t);
    s16 speed = func_arm9_02049800(t);
    s16 reg = func_arm9_02049800(t);
    s16 id = sub_0204cdb4(start, count, color, mode, speed);
    if (reg != -1) {
        t->regs[reg] = id;
        func_arm9_0203E960(t->index, (mode << 5) / speed + 1);
    }
    func_arm9_0203EC50(t);
}

/* 0x02048E14 */
void func_arm9_02048E14(ScriptThread *t)
{
    u16 keys = sub_02080abc();
    if ((keys & func_arm9_020497B0(t, (s16)t->pc[1])) != 0
        || (t->sprite2 != 0xffff && sub_0202bf7c(t->sprite2) == 1)) {
        t->pc += 2;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02048E80 */
void func_arm9_02048E80(ScriptThread *t)
{
    s16 id = func_arm9_02049800(t);
    s16 d = func_arm9_02049800(t);
    sub_02033b88(id, d);
    sub_0203315c(id);
}

/* 0x02048EB0 */
void func_arm9_02048EB0(ScriptThread *t)
{
    s16 v = func_arm9_02049800(t);
    sub_0203383c(sub_020588e8(), v);
}

/* 0x02048ECC */
void func_arm9_02048ECC(ScriptThread *t)
{
    s16 i = func_arm9_020497B0(t, (s16)t->pc[1]);
    s16 v = func_arm9_020497B0(t, (s16)t->pc[2]);
    s16 n = sub_02030640(i);
    if (v <= n) {
        t->pc += 3;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02048F24: is there a Digimon of this species in the first ten places? */
void func_arm9_02048F24(ScriptThread *t)
{
    s16 species = func_arm9_020497B0(t, (s16)t->pc[1]);
    s32 i;

    for (i = 0; i < 10; i++) {
        s32 id = sub_02030b1c(i);
        if (id != 0) {
            DigimonData *mon = sub_02032ae4(id);
            if (mon->species == species) {
                t->pc += 2;
                return;
            }
        }
    }
    t->pc += t->pc[0];
}

/* 0x02048F90: is the pen in the rectangle? */
void func_arm9_02048F90(ScriptThread *t)
{
    s16 left = func_arm9_020497B0(t, (s16)t->pc[1]);
    s16 top = func_arm9_020497B0(t, (s16)t->pc[2]);
    s16 width = func_arm9_020497B0(t, (s16)t->pc[3]);
    s16 height = func_arm9_020497B0(t, (s16)t->pc[4]);
    s16 x = sub_0208118c();
    s16 y = sub_0208119c();
    if (sub_0208117c() == 1 && x >= left && x < left + width && y >= top && y < top + height) {
        t->pc += 5;
    } else {
        t->pc += t->pc[0];
    }
}

/* 0x02049054 */
void func_arm9_02049054(ScriptThread *t)
{
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* 0x02049074 */
void func_arm9_02049074(ScriptThread *t)
{
    if (t->parent == 0xff) {
        return;
    }
    func_arm9_0203EBC4(t->parent);
}

/* 0x0204908C */
void func_arm9_0204908C(ScriptThread *t)
{
    s16 kind = func_arm9_02049800(t);
    StageTask *o = sub_02082320(func_arm9_020490E4, 0x107);
    o->state = 0;
    o->wait = 0;
    o->kind = kind - 100;
    o->thread = t->index;
    func_arm9_0203E950(t->index);
    func_arm9_0203EC50(t);
}

/* Scenes that 020490E4 starts, and "is it over"; without the second one the task waits for ever */
extern void (*D_0211DA8C[5])(void);
extern u8 (*D_0211DAA0[5])(void);

/* 0x020490E4 */
void func_arm9_020490E4(void)
{
    StageTask *o = sub_0208245c();

    if (o->wait != 0) {
        o->wait--;
        return;
    }
    switch (o->state) {
    case 0:
        sub_0202a610(10);
        func_arm9_0203E534();
        D_0211DA8C[o->kind]();
        if (D_0211DAA0[o->kind] == 0) {
            o->state = 500;
        } else {
            o->state = 300;
        }
        break;
    case 300:
        if (D_0211DAA0[o->kind]() != 0) {
            o->state = 10000;
        }
        break;
    case 500:
        break;
    case 10000:
        func_arm9_0203E50C();
        o->wait = 0x20;
        o->state++;
        break;
    case 10001:
        func_arm9_0203E548();
        func_arm9_0203EBC4(o->thread);
        sub_020823d8(o);
        break;
    }
}

/* 0x020491F4 */
void func_arm9_020491F4(ScriptThread *t)
{
    sub_02049a98(func_arm9_02049880(t));
    func_arm9_0203EC50(t);
}

/* 0x02049210: shows the map with this number on the main screen */
void func_arm9_02049210(ScriptThread *t)
{
    ScriptTask *o;
    PlaceData *place;
    u16 id;

    func_arm9_02046680(t);
    o = func_arm9_0203E4F4();
    if (o->unk2C != 0) {
        return;
    }
    id = func_arm9_02049800(t);
    place = sub_020ce7ec(id);
    func_ov00_02200754();
    sub_020603a0();
    func_ov00_021FEDC8();
    func_ov00_02200808(id, 0, 0);
    D_0218A4A0.unk5C = D_02207978[place->unk4 - 1];
    sub_0204cba0(0x4000, 1, &D_0218A4A0.unk5C);
    sub_0204c19c();
}

/* 0x020492A4: the same on the sub screen, and the player is in this place now */
void func_arm9_020492A4(ScriptThread *t)
{
    s32 i;
    u16 id = func_arm9_02049800(t);
    PlaceData *place = sub_020ce7ec(id);

    if (sub_0202eafc(0xc1d) == 0) {
        func_ov00_022007AC();
        sub_020603f0();
        func_ov00_021FEE14();
        func_ov00_022009DC(id, 0, 0);
    }
    D_0218A504.unk5C = D_02207978[place->unk4 - 1];
    sub_0204cbb4(0x4000, 1, &D_0218A504.unk5C);
    sub_0204c1b4();
    if (place->unk0 != 0xffff) {
        func_ov00_022037C8(place->unk0);
        func_ov00_022037F8(place->unk2);
        func_ov00_022037D8(place->unk6);
    }
    sub_0202ea98(0xc1e);
    sub_0202ea98(0xbc1);
    if (id < 0x35) {
        sub_0202ea00(0xbce);
    } else {
        sub_0202ea98(0xbce);
    }
    sub_0202ea00(0xc2c);
    func_arm9_0203E8EC((s16)0x800b, -1);
    for (i = 0; i < 0x20; i++) {
        D_0214B0C8[i] = 0;
    }
    for (i = 0; i < 0x30; i++) {
        D_0214B148[i] = 0;
    }
}

/* 0x020493E4: switch, calls the script that stands beside the value; up to 64 values */
void func_arm9_020493E4(ScriptThread *t)
{
    s16 keys[0x40];
    s32 scripts[0x40];
    s16 key;
    s32 script;
    s32 i;
    s16 n;

    n = func_arm9_02049800(t);
    key = func_arm9_02049800(t);
    script = func_arm9_02049880(t);
    for (i = 0; i < n; i++) {
        keys[i] = func_arm9_02049800(t);
        scripts[i] = func_arm9_02049880(t);
    }
    for (i = 0; i < n; i++) {
        if (key == keys[i]) {
            script = scripts[i];
            break;
        }
    }
    func_arm9_02049774(t, script);
}

/* 0x02049494: switch, goes on at the place that stands beside the value */
void func_arm9_02049494(ScriptThread *t)
{
    s16 keys[0x40];
    s32 scripts[0x40];
    s16 key;
    s32 script;
    s32 i;
    s16 n;

    n = func_arm9_02049800(t);
    key = func_arm9_02049800(t);
    script = func_arm9_02049880(t);
    for (i = 0; i < n; i++) {
        keys[i] = func_arm9_02049800(t);
        scripts[i] = func_arm9_02049880(t);
    }
    for (i = 0; i < n; i++) {
        if (key == keys[i]) {
            script = scripts[i];
            break;
        }
    }
    t->pc = SCRIPT_AT(script);
}

/* 0x0204954C */
void func_arm9_0204954C(ScriptThread *t)
{
    ScriptTask *task = func_arm9_0203E4F4();
    SceneTask *o;
    struct Quest *q;

    task->unk38 = -1;
    o = sub_02082320(func_arm9_020495D8, 0x107);
    o->state = 0;
    o->wait = 0;
    q = func_ov00_021FA988();
    if (q == 0 || q->unk3 == -1 || sub_0202eafc(q->flag2A) == 0) {
        o->kind = -1;
    } else {
        o->kind = q->unk3;
    }
    func_arm9_0203E8EC((s16)0x8024, -1);
    func_arm9_0203EC50(t);
}

/* 0x020495D8 */
void func_arm9_020495D8(void)
{
    SceneTask *o = sub_0208245c();
    s32 r;

    if (o->wait > 0) {
        o->wait--;
        return;
    }
    switch (o->state) {
    case 0:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->wait = 0x20;
        o->state++;
        break;
    case 1:
        o->state++;
        break;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        func_ov00_021FEE9C();
        func_02200C94();
        o->state++;
        break;
    case 3:
        func_arm9_0203E534();
        sub_020c9fc0(o->kind);
        o->state = 300;
        break;
    case 300:
        r = sub_020ca004();
        if (r == -1) {
            return;
        }
        func_arm9_0203E8EC((s16)0x8024, r);
        o->state = 10000;
        break;
    case 10000:
        func_arm9_0203E50C();
        o->state++;
        break;
    case 10001:
        reg_GX_POWCNT |= 0x8000;
        sub_0202de40();
        sub_0202de5c();
        o->state++;
        break;
    case 10002:
        func_arm9_0203E548();
        func_arm9_0203E8EC((s16)0x8012, 1);
        sub_020823d8(o);
        break;
    }
}

/* 0x02049774: goes on at another place of the script file and remembers this one, four deep */
void func_arm9_02049774(ScriptThread *t, s32 script)
{
    s32 i;
    for (i = 3; i > 0; i--) {
        t->stack[i] = t->stack[i - 1];
    }
    t->stack[0] = t->pc;
    t->pc = SCRIPT_AT(script);
}

/* 0x020497B0: value of a number in a script: 0x8001 to 0x8008 = register of the thread, 0x8009 to 0x8049 = variable of
   all scripts. ROM bug: the last number, 0x8049, is behind the end of the 64 variables */
s16 func_arm9_020497B0(ScriptThread *t, s16 v)
{
    if (v <= (s16)0x8008) {
        v = t->regs[v + 0x7fff];
    } else if (v <= (s16)0x8008 + 0x41) {
        v = D_0214B048[v + 0x7ff7];
    }
    return v;
}

/* 0x02049800: value of the next argument */
s16 func_arm9_02049800(ScriptThread *t)
{
    s16 v = t->pc[0];
    if (v <= (s16)0x8008) {
        v = t->regs[v + 0x7fff];
    } else if (v <= (s16)0x8008 + 0x41) {
        v = D_0214B048[v + 0x7ff7];
    }
    t->pc += 1;
    return v;
}

/* 0x02049864: a word in the script */
s32 func_arm9_02049864(ScriptThread *t, s32 i)
{
    return *(t->pc + i) + (*(t->pc + i + 1) << 16);
}

/* 0x02049880: the next word */
s32 func_arm9_02049880(ScriptThread *t)
{
    s32 v = t->pc[0] + (t->pc[1] << 16);
    t->pc += 2;
    return v;
}

/* ==== NEXT BLOCK ==== */

/* ---- own data with values ---- */

const s8 D_02118108[4] = { 0, 0, 0, 1 };
const s32 D_0211810C[4] = { 18, 13, 18, 13 };

void (*D_0211DA7C[4])(void *thread) = {
    sub_0202e7a8,
    func_ov17_022A6648,
    sub_0202e7ac,
    func_ov17_022A4CA0,
};

void (*D_0211DA8C[5])(void) = {
    sub_0207d7b4,
    sub_0205ec50,
    sub_0205ec78,
    func_ov12_022A5710,
    sub_0205eca0,
};

u8 (*D_0211DAA0[5])(void) = {
    0,
    sub_0205ec5c,
    sub_0205ec84,
    func_ov12_022A56F4,
    sub_0205ecac,
};

void (*D_0211DAB4[6])(void) = {
    0,
    0,
    0,
    sub_020e5cbc,
    sub_020e5b38,
    sub_020d5bd8,
};

s32 (*D_0211DACC[6])(void) = {
    0,
    0,
    0,
    sub_020e5d04,
    sub_020e5b50,
    sub_020d5c00,
};

/* The commands of the scripts, ten in a row; 32, 188 and 235 have none */
ScriptCommand D_0211DAE4[385] = {
    /* 0 */
    func_arm9_0203EC60, func_arm9_0203EC7C, func_arm9_0203ED54, func_arm9_0203ED70, func_arm9_0203ED98,
    func_arm9_0203EDF8, func_arm9_0203EEE4, func_arm9_0203ED40, func_arm9_0203EE20, func_arm9_0203EE74,
    /* 10 */
    func_arm9_0203EE84, func_arm9_0203EE94, func_arm9_0203EEBC, func_arm9_0203EF38, func_arm9_0203EF74,
    func_arm9_0203EF9C, func_arm9_0203EFC0, func_arm9_0203F060, func_arm9_0203EFE4, func_arm9_0203F014,
    /* 20 */
    func_arm9_0203F034, func_arm9_0203F084, func_arm9_0203F0A8, func_arm9_0203F1C8, func_arm9_0203F2C8,
    func_arm9_0203F360, func_arm9_0203F628, func_arm9_0203F6A8, func_arm9_0203F74C, func_arm9_0203F7DC,
    /* 30 */
    func_arm9_0203F880, func_arm9_0203F934, 0, func_arm9_0203FBE8, func_arm9_0203FC64,
    func_arm9_0203FDC0, func_arm9_0203FF34, func_arm9_02040054, func_arm9_02041CF0, func_arm9_02041D24,
    /* 40 */
    func_arm9_02041D84, func_arm9_02041DCC, func_arm9_02041E14, func_arm9_02041F4C, func_arm9_02041FB0,
    func_arm9_02042014, func_arm9_020402A8, func_arm9_020402C0, func_arm9_020402D8, func_arm9_0203FC48,
    /* 50 */
    func_arm9_0203FC54, func_arm9_02040324, func_arm9_02040360, func_arm9_020403B4, func_arm9_020403CC,
    func_arm9_020403FC, func_arm9_02040414, func_arm9_02040444, func_arm9_0204045C, func_arm9_0204048C,
    /* 60 */
    func_arm9_020404F8, func_arm9_02040AB8, func_arm9_02040AF0, func_arm9_02040B40, func_arm9_02040B6C,
    func_arm9_02040BB0, func_arm9_02040BC8, func_arm9_02040D74, func_arm9_02040DB0, func_arm9_02040E4C,
    /* 70 */
    func_arm9_02040E84, func_arm9_02040ED4, func_arm9_02040EE0, func_arm9_02040F00, func_arm9_02040F78,
    func_arm9_02041008, func_arm9_02041058, func_arm9_020410C0, func_arm9_020410CC, func_arm9_020410EC,
    /* 80 */
    func_arm9_020410FC, func_arm9_02041128, func_arm9_0204113C, func_arm9_02041168, func_arm9_02041174,
    func_arm9_02041194, func_arm9_020411A0, func_arm9_020411C0, func_arm9_020411D0, func_arm9_020411FC,
    /* 90 */
    func_arm9_02041208, func_arm9_02041228, func_arm9_02041234, func_arm9_02041254, func_arm9_02041264,
    func_arm9_02041290, func_arm9_020412A8, func_arm9_020412D8, func_arm9_020412F0, func_arm9_02041320,
    /* 100 */
    func_arm9_0204135C, func_arm9_020413AC, func_arm9_020413C4, func_arm9_020413F4, func_arm9_0204140C,
    func_arm9_0204143C, func_arm9_02041478, func_arm9_020414C8, func_arm9_020414E0, func_arm9_02041510,
    /* 110 */
    func_arm9_02041528, func_arm9_02041558, func_arm9_02041570, func_arm9_020415A0, func_arm9_020415B8,
    func_arm9_020415E8, func_arm9_02041600, func_arm9_02041630, func_arm9_02041648, func_arm9_0204057C,
    /* 120 */
    func_arm9_020405E8, func_arm9_0204066C, func_arm9_020406E4, func_arm9_0203FB9C, func_arm9_0203FBB4,
    func_arm9_02041708, func_arm9_02041760, func_arm9_020417D4, func_arm9_02041804, func_arm9_02041908,
    /* 130 */
    func_arm9_02041938, func_arm9_02042088, func_arm9_020420B0, func_arm9_020421F8, func_arm9_02042128,
    func_arm9_02042434, func_arm9_02042474, func_arm9_020424A8, func_arm9_02042520, func_arm9_020425D0,
    /* 140 */
    func_arm9_02042604, func_arm9_02042638, func_arm9_0204264C, func_arm9_02042780, func_arm9_02042798,
    func_arm9_02042AF8, func_arm9_02042B4C, func_arm9_02040764, func_arm9_0204085C, func_arm9_02041980,
    /* 150 */
    func_arm9_02041998, func_arm9_02040E04, func_arm9_02040E1C, func_arm9_02042BA0, func_arm9_02042C20,
    func_arm9_02042DD0, func_arm9_02042E40, func_arm9_02046EF8, func_arm9_02046FA0, func_arm9_02043E5C,
    /* 160 */
    func_arm9_02043ECC, func_arm9_02043EEC, func_arm9_02043F0C, func_arm9_02043F1C, func_arm9_02043F2C,
    func_arm9_02043F3C, func_arm9_02043F4C, func_arm9_02043FC8, func_arm9_02044048, func_arm9_020441C4,
    /* 170 */
    func_arm9_02044334, func_arm9_02044498, func_arm9_02044514, func_arm9_02044568, func_arm9_0204470C,
    func_arm9_02044828, func_arm9_02044854, func_arm9_0203EC98, func_arm9_02044918, func_arm9_020419C8,
    /* 180 */
    func_arm9_02041B58, func_arm9_02041BFC, func_arm9_02041C54, func_arm9_0204096C, func_arm9_02040A08,
    func_arm9_02045A5C, func_arm9_020454F8, func_arm9_02045C34, 0, func_arm9_02045D14,
    /* 190 */
    func_arm9_02045DE0, func_arm9_02045E34, func_arm9_020422AC, func_arm9_02040BF8, func_arm9_02040C30,
    func_arm9_02040C80, func_arm9_02040CB8, func_arm9_02040D08, func_arm9_02040D34, func_arm9_02044EB0,
    /* 200 */
    func_arm9_02044F04, func_arm9_02044F5C, func_arm9_02044F60, func_arm9_02044F90, func_arm9_02044FA8,
    func_arm9_02044FDC, func_arm9_02044FEC, func_arm9_02045018, func_arm9_02045044, func_arm9_0203F308,
    /* 210 */
    func_arm9_02045088, func_arm9_02045248, func_arm9_02045538, func_arm9_020455E0, func_arm9_02045614,
    func_arm9_02045648, func_arm9_02045674, func_arm9_02045688, func_arm9_02045698, func_arm9_02045718,
    /* 220 */
    func_arm9_020457C4, func_arm9_020457DC, func_arm9_02043930, func_arm9_02043A34, func_arm9_02045810,
    func_arm9_0204585C, func_arm9_02043B38, func_arm9_02043BB0, func_arm9_0203F5FC, func_arm9_0203F608,
    /* 230 */
    func_arm9_02043E8C, func_arm9_020454F4, func_arm9_0203F42C, func_arm9_0203F59C, func_arm9_0203F480,
    0, func_arm9_02045998, func_arm9_02043C28, func_arm9_02045F18, func_arm9_02044868,
    /* 240 */
    func_arm9_02045ED8, func_arm9_02041BC8, func_arm9_020460E4, func_arm9_020460FC, func_arm9_02046108,
    func_arm9_02046150, func_arm9_0204681C, func_arm9_020469E0, func_arm9_02046CC8, func_arm9_02046CD4,
    /* 250 */
    func_arm9_02046CE0, func_arm9_02041678, func_arm9_02041690, func_arm9_020416C0, func_arm9_020416D8,
    func_arm9_02047048, func_arm9_020470D8, func_arm9_02047374, func_arm9_020473FC, func_arm9_02047694,
    /* 260 */
    func_arm9_02047768, func_arm9_0204783C, func_arm9_020478C4, func_arm9_0204794C, func_arm9_0204797C,
    func_arm9_02045C74, func_arm9_02045FBC, func_arm9_02046054, func_arm9_0204608C, func_arm9_0203F3C0,
    /* 270 */
    func_arm9_0203F3CC, func_arm9_0203F3D8, func_arm9_020455A0, func_arm9_020454CC, func_arm9_02045F80,
    func_arm9_02042988, func_arm9_020429E4, func_arm9_02042A40, func_arm9_02042A9C, func_arm9_020479C4,
    /* 280 */
    func_arm9_02045288, func_arm9_020452C8, func_arm9_02044F64, func_arm9_02047BFC, func_arm9_02047C00,
    func_arm9_0203EDBC, func_arm9_02040188, func_arm9_02040218, func_arm9_02047C2C, func_arm9_02047C94,
    /* 290 */
    func_arm9_02047D28, func_arm9_02047DF8, func_arm9_020428E0, func_arm9_02042934, func_arm9_02044F70,
    func_arm9_02047D8C, func_arm9_0204184C, func_arm9_020418A0, func_arm9_0203EE40, func_arm9_02047E1C,
    /* 300 */
    func_arm9_02047EE0, func_arm9_02047FA4, func_arm9_02048058, func_arm9_020484F4, func_arm9_020485A8,
    func_arm9_020489FC, func_arm9_02048A34, func_arm9_02048A6C, func_arm9_02048AD8, func_arm9_02048B44,
    /* 310 */
    func_arm9_02048BF8, func_arm9_02048CAC, func_arm9_02048D60, func_arm9_0203ECF8, func_arm9_02048E14,
    func_arm9_02048E80, func_arm9_02048ECC, func_arm9_02048F24, func_arm9_02048F90, func_arm9_02049054,
    /* 320 */
    func_arm9_02049074, func_arm9_0204908C, func_arm9_020491F4, func_arm9_02048EB0, func_arm9_02041A18,
    func_arm9_02042730, func_arm9_02042758, func_arm9_02042880, func_arm9_020428B0, func_arm9_02041AF8,
    /* 330 */
    func_arm9_02041B24, func_arm9_02049210, func_arm9_020492A4, func_arm9_020493E4, func_arm9_02049494,
    func_arm9_0203F9F4, func_arm9_0203FAA8, func_arm9_020458A8, func_arm9_02045920, func_arm9_0204954C,
    /* 340 */
    func_arm9_0204476C, func_arm9_020447DC, func_arm9_02044BE0, func_arm9_02045724, func_arm9_020456F8,
    func_arm9_02045C9C, func_arm9_02045CD0, func_arm9_02046180, func_arm9_02046200, func_arm9_020462E8,
    /* 350 */
    func_arm9_02046314, func_arm9_02046340, func_arm9_02046368, func_arm9_02046390, func_arm9_02046708,
    func_arm9_0204676C, func_arm9_02046118, func_arm9_020467F4, func_arm9_02046808, func_arm9_020467AC,
    /* 360 */
    func_arm9_02043C6C, func_arm9_02043CB0, func_arm9_02043D00, func_arm9_02043D54, func_arm9_02043DA8,
    func_arm9_02043DDC, func_arm9_02043E1C, func_arm9_020463F4, func_arm9_02046530, func_arm9_020465CC,
    /* 370 */
    func_arm9_020469EC, func_arm9_02046A14, func_arm9_02046B5C, func_arm9_02046BD4, func_arm9_02046C44,
    func_arm9_02046CBC, func_arm9_02046B20, func_arm9_020465F8, func_arm9_02046604, func_arm9_02046680,
    /* 380 */
    func_arm9_02046EF4, func_arm9_02045E88, func_arm9_02046A64, func_arm9_02046AAC, func_arm9_02046B14,
};
