#include "types.h"

typedef struct {
    void *key;
    s32 value;
} Ent02098BE0;

typedef struct {
    u8 pad0[0x1a34];
    Ent02098BE0 ent[0x20];
} Obj02098BE0;

extern s32 func_0201DCC0(void *a, void *b);

s32 func_arm9_02098BE0(Obj02098BE0 *o, void *b) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (o->ent[i].key == 0) {
            break;
        }
        if (func_0201DCC0(b, o->ent[i].key) == 0) {
            return o->ent[i].value;
        }
    }
    return 0;
}
