#include "types.h"
#include "ov02_a.h"

typedef struct ResPtrs {
    void *a;
    void *b;
    void *c;
} ResPtrs;

extern void *data_0218EA0C;

/* 0x02228D14: release the three resources loaded by 0x02228CD0 */
void func_ov02_02228D14(ResPtrs *res) {
    void *p;
    p = res->a;
    if (p != NULL) {
        func_020807CC();
    }
    func_020C6D28(data_0218EA0C, p);
    p = res->b;
    if (p != NULL) {
        func_020807CC();
    }
    func_020C6D28(data_0218EA0C, p);
    p = res->c;
    if (p != NULL) {
        func_020807CC();
    }
    func_020C6D28(data_0218EA0C, p);
}
