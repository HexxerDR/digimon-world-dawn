#include "types.h"
#include "ov02_b.h"

/* Returns 4 if move slot 4 holds a kind-2 move, else -1. */
s32 func_ov02_0224C4EC(EnemyData *p) {
    if (p->moves[4] != 0xFFFF && p->moves[4] != -1) {
        if (GetMoveKind(p->moves[4]) == 2) {
            return 4;
        }
    }
    return -1;
}
