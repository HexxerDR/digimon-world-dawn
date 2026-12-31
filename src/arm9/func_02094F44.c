#include "types.h"

// GetNotFoundInet-like (NitroDWC ac result): error code from the furthest connection state and the AP type.
typedef struct AcHold {
    u8 pad0[0x10];
    s32 errorTest;
    u8 endState;
    u8 type;
    u8 endSequence;
} AcHold;

s32 func_arm9_02094F44(AcHold *main) {
    s32 code;

    if (main->endSequence < 10) {
        if (main->endState == 3) {
            code = -51100 - main->type;
        } else if (main->endState == 4) {
            code = -51200 - main->type;
        } else {
            code = -51300 - main->type;
        }
    } else if (main->endSequence < 13) {
        code = -52000 - main->type;
    } else {
        code = main->errorTest;
        if (code == 0) {
            code = -50000 - main->type;
        } else if (code == -1) {
            code = -52100 - main->type;
        } else if (code == -2) {
            code = -52200 - main->type;
        } else if (code == -3) {
            code = -52300 - main->type;
        } else if (code == -4) {
            code = -53000 - main->type;
        } else if (code == -5) {
            code = -53100 - main->type;
        } else if (code == -6) {
            code = -53200 - main->type;
        }
    }
    return code;
}
