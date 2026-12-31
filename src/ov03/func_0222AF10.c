#include "types.h"

// Wi-Fi setup utility: callback of the access-point operations started by func_ov03_0222AE8C (Thumb)

typedef struct {
    s16 type;
    s16 result;
} Ov03ApEvent;

typedef void (*Ov03ApCallback)(s32, s32);

s32 func_0208450C(s32 a, s32 b, s32 c);
s32 func_0208403C(s32 a, s32 b, s32 c);
s32 func_02084544(void);
void func_02084888(void);
extern s32 data_02252478;
extern Ov03ApCallback data_0225247C;
extern s32 data_02252470;
extern s32 data_02252474;
extern s32 data_02252464;
extern s32 data_02252480;
extern s32 data_02252484;
extern s32 data_0225246C;

void func_ov03_0222AF10(Ov03ApEvent *p)
{
    if (p == NULL) {
        return;
    }
    switch (p->type) {
    case 1:
        if (p->result == 0) {
            if (data_02252478 == 4) {
                data_02252478 = 3;
                if (data_0225247C) {
                    data_0225247C(6, 0);
                }
            } else if (data_02252478 == 6) {
                if (func_0208450C(data_02252470, data_02252474, data_02252464) == 3) {
                    return;
                }
                data_02252478 = 3;
                if (data_0225247C) {
                    data_0225247C(2, 0);
                }
            } else if (data_02252478 == 8) {
                if (func_0208403C(data_02252480, data_02252484, data_0225246C) == 3) {
                    return;
                }
                data_02252478 = 3;
                if (data_0225247C) {
                    data_0225247C(2, 0);
                }
            }
        } else {
            data_02252478 = 1;
            if (data_0225247C) {
                data_0225247C(2, 0);
            }
        }
        break;
    case 3:
        if (p->result == 0) {
            if (data_02252478 == 6) {
                data_02252478 = 5;
                if (data_0225247C) {
                    data_0225247C(8, 0);
                }
            }
        } else {
            data_02252478 = 3;
            if (data_0225247C) {
                data_0225247C(9, 0);
            }
        }
        break;
    case 5:
        if (p->result == 0) {
            if (data_02252478 == 8) {
                data_02252478 = 7;
                if (data_0225247C) {
                    data_0225247C(0xc, 0);
                }
            }
        } else {
            data_02252478 = 3;
            if (data_0225247C) {
                data_0225247C(0xd, 0);
            }
        }
        break;
    case 4:
        if (p->result == 0) {
            if (data_02252478 == 4) {
                data_02252478 = 3;
                if (data_0225247C) {
                    data_0225247C(0xa, 0);
                }
            } else if (data_02252478 == 6) {
                if (func_0208450C(data_02252470, data_02252474, data_02252464) == 3) {
                    return;
                }
                data_02252478 = 3;
                if (data_0225247C) {
                    data_0225247C(2, 0);
                }
            } else if (data_02252478 == 2) {
                if (func_02084544() == 3) {
                    return;
                }
                data_02252478 = 3;
                if (data_0225247C) {
                    data_0225247C(2, 0);
                }
            } else if (data_02252478 == 8) {
                if (func_0208403C(data_02252480, data_02252484, data_0225246C) == 3) {
                    return;
                }
                data_02252478 = 3;
                if (data_0225247C) {
                    data_0225247C(2, 0);
                }
            }
        } else {
            data_02252478 = 3;
            if (data_0225247C) {
                data_0225247C(0xb, 0);
            }
        }
        break;
    case 6:
        if (p->result == 0) {
            if (data_02252478 == 4) {
                data_02252478 = 3;
                if (data_0225247C) {
                    data_0225247C(0xe, 0);
                }
            } else if (data_02252478 == 6) {
                if (func_0208450C(data_02252470, data_02252474, data_02252464) == 3) {
                    return;
                }
                data_02252478 = 3;
                if (data_0225247C) {
                    data_0225247C(2, 0);
                }
            } else if (data_02252478 == 2) {
                if (func_02084544() == 3) {
                    return;
                }
                data_02252478 = 3;
                if (data_0225247C) {
                    data_0225247C(2, 0);
                }
            } else if (data_02252478 == 8) {
                if (func_0208403C(data_02252480, data_02252484, data_0225246C) == 3) {
                    return;
                }
                data_02252478 = 3;
                if (data_0225247C) {
                    data_0225247C(2, 0);
                }
            } else {
                data_02252478 = 3;
            }
        } else {
            data_02252478 = 3;
            if (data_0225247C) {
                data_0225247C(0xf, 0);
            }
        }
        break;
    case 2:
        if (p->result == 0) {
            if (data_02252478 == 2) {
                func_02084888();
                data_02252478 = 0;
                if (data_0225247C) {
                    data_0225247C(0x14, 0);
                }
            }
        } else {
            data_02252478 = 3;
            if (data_0225247C) {
                data_0225247C(2, 0);
            }
        }
        break;
    case 7:
        if (data_02252478 == 5) {
            if (data_0225247C) {
                data_0225247C(5, 0);
            }
        }
        break;
    case 0:
    default:
        if (data_0225247C) {
            data_0225247C(1, 0);
        }
        break;
    }
}
