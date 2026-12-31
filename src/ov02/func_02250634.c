#include "types.h"
#include "ov02_b.h"

u8 func_ov02_02250634(void) {
    if (data_02180F9C != NULL) {
        return data_02180F9C->unk5B;
    }
    return 1;
}
