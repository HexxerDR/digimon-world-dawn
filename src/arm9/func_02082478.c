#include "types.h"
#include "arm9_lib9.h"

typedef struct Node2478 {
    u8 pad0[8];
    struct Node2478 *next;
    u8 pad1[8];
    u32 key;
} Node2478;

Node2478 *sub_0208246c(void);

Node2478 *func_arm9_02082478(u32 key)
{
    Node2478 *n;
    for (n = sub_0208246c()->next; n->next != 0; n = n->next) {
        if (n->key == key) {
            return n;
        }
    }
    return 0;
}
