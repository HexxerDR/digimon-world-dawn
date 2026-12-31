#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Calls through the function pointer stored at 0x022522F8 with the second argument. */
extern void (*data_022522F8)(void *);

void func_ov03_022280D8(void *unused, void *arg) {
    data_022522F8(arg);
}
