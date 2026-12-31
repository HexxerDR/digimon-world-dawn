#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0xd8];
    u8 st;
} O_020CB9C8;

extern void func_02287108(void);
extern void func_02287698(void);
extern void func_02287308(void);
extern void sub_020cba20(void *);
extern void sub_020cba9c(void *);

void func_arm9_020CB9C8(void)
{
    O_020CB9C8 *o = (O_020CB9C8 *)sub_0208245c();
    switch (o->st) {
    case 0:
        func_02287108();
        break;
    case 1:
        func_02287698();
        break;
    case 2:
        func_02287308();
        break;
    case 3:
        break;
    case 4:
        sub_020cba20(o);
        break;
    case 5:
        sub_020cba9c(o);
        break;
    }
}
