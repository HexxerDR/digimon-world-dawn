#include "types.h"
#include "ov02_a.h"

/* 0x0222CDF8: store (a, b) in the first free pair slot; FALSE if all 10 are used */
BOOL Battle_AddPair(s16 a, s16 b) {
    s32 i;
    BattlePair *pair = g_Battle->pairs;
    for (i = 0; i < 10; i++) {
        if (pair->a == -1) {
            pair->a = a;
            pair->b = b;
            return TRUE;
        }
        pair++;
    }
    return FALSE;
}
