#include "types.h"
#include "ov03_h.h"

typedef struct Node {
    s32 a;
    struct Node *p;
    struct Node *q;
    s32 d;
} Node;

Node *sub_0224bb48(s32, s32);

Node *func_ov03_0224C46C(void)
{
    Node *n = sub_0224bb48(0x10, 4);
    n->a = 0;
    n->p = (Node *)&n->q;
    n->q = n;
    n->d = 0;
    return n;
}
