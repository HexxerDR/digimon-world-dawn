#include "types.h"

typedef struct Ftr02248638 {
    u8 pad0[0x14];
    s32 hp;
    s32 maxHp;
    u8 pad1C[0xD8 - 0x1C];
} Ftr02248638;

typedef struct Battle02248638 {
    u8 pad0[0x2C70];
    Ftr02248638 fighters[12];
    u8 pad3690[0x3EB8 - 0x3690];
    s8 cur;
    u8 pad3EB9[0x74D0 - 0x3EB9];
    u8 phase;
} Battle02248638;

s32 func_02055D18(s32 species);
s32 func_02055CA0(s32 id);

#define HP_BELOW(pct) (f->hp < f->maxHp * (pct) / 100)

s32 func_ov02_02248638(Battle02248638 *battle, s32 species, s32 peek)
{
    Ftr02248638 *f = &battle->fighters[battle->cur];
    s32 action = 0;

    if (battle->cur > 5 && func_02055CA0(func_02055D18(species)) >= 2) {
        switch (func_02055D18(species)) {
        case 0x1F6:
        case 0x22B:
        case 0x22E:
            if (battle->phase == 0 && HP_BELOW(50)) {
                action = 1;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x1F9:
        case 0x1FC:
            if (battle->phase == 0 && HP_BELOW(60)) {
                action = 7;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x1FF:
            if (battle->phase == 0 && HP_BELOW(80)) {
                action = 5;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(40)) {
                action = 7;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x202:
            if (battle->phase == 0 && HP_BELOW(80)) {
                action = 9;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(60)) {
                action = 13;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 2 && HP_BELOW(40)) {
                action = 11;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x206:
        case 0x209:
            if (battle->phase == 0 && HP_BELOW(70)) {
                action = 1;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(40)) {
                action = 5;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x20C:
        case 0x20F:
            if (battle->phase == 0 && HP_BELOW(70)) {
                action = 1;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(40)) {
                action = 3;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x212:
        case 0x2B3:
            if (battle->phase == 0 && HP_BELOW(80)) {
                action = 1;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(50)) {
                action = 11;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 2 && HP_BELOW(30)) {
                action = 5;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x215:
        case 0x2B9:
            if (battle->phase == 0 && HP_BELOW(90)) {
                action = 9;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(70)) {
                action = 9;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 2 && HP_BELOW(50)) {
                action = 7;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        case 0x218:
        case 0x21A:
            if (battle->phase == 0 && HP_BELOW(80)) {
                action = 1;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 1 && HP_BELOW(60)) {
                action = 3;
                if (peek == 0) {
                    battle->phase++;
                }
            } else if (battle->phase == 2 && HP_BELOW(40)) {
                action = 5;
                if (peek == 0) {
                    battle->phase++;
                }
            }
            break;
        }
    }
    return action;
}