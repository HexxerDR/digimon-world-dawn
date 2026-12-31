#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad[0x234];
    long a[5];
    long g[15];
} P0228BF30;

typedef struct {
    u8 pad0[4];
    long w4;
} Q0228BF30;

typedef struct {
    u8 pad0[0x1c];
    P0228BF30 *p;
    u8 pad1[0x2c - 0x20];
    Q0228BF30 *q;
    u8 pad2[0x38 - 0x30];
    long w38;
} Obj0228BF30;

long sub_0228cf3c(Obj0228BF30 *);

/* is choice j of the given stage the one already picked there? */
static inline s32 IsPicked(P0228BF30 *p, const long stage, long j)
{
    return p->a[stage] == p->g[stage * 3 + j];
}

void func_ov07_0228BF30(Obj0228BF30 *o)
{
    long found;
    long mode;
    long m;
    long k;
    long row;
    long i;
    long j;
    int n;
    P0228BF30 *p;

    mode = sub_0228cf3c(o);
    func_02030714(o->w38);
    n = func_020307FC();
    func_02030714(o->q->w4);
    m = func_020307FC();
    if (mode == 0) {
        func_0201A154(&o->p->g[0], -1, 0x3c);
    } else if (mode == 1) {
        for (i = n + 1; i < 5; i++) {
            for (j = 0; j < 3; j++) {
                if (o->p->g[i * 3 + j] != 0xffff) {
                    o->p->g[i * 3 + j] = -1;
                }
            }
        }
    }
    k = n + 1;
    if (k >= 5) return;
    row = k * 3;
    func_0228BE78(&o->p->g[row], o->w38);
    if (mode != 0) return;
    if (k > m) return;
    p = o->p;
    found = 0;
    for (j = 0; j < 3; j++) {
        if (IsPicked(p, n + 1, j)) {
            found = 1;
            break;
        }
    }
    if (found && j == 0) {
        p->g[j + row] = -1;
        return;
    }
    if (found) {
        p->g[j + (n + 1) * 3] = p->g[(n + 1) * 3];
        o->p->g[(n + 1) * 3] = -1;
    }
}
