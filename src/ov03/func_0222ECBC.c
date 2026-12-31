#include "types.h"

// Wi-Fi setup utility: callback of the access-point operations started by func_ov03_0222EC38 (twin of func_ov03_0222AF10 with two more event types) (Thumb)

typedef struct {
    s16 type;
    s16 result;
} Ov03ApEvent;

typedef void (*Ov03ApCallback)(s32, s32);

s32 func_0208450C(s32 a, s32 b, s32 c);
s32 func_0208403C(s32 a, s32 b, s32 c);
s32 func_02084544(void);
void func_02084888(void);
extern s32 data_022524DC;
extern Ov03ApCallback data_02252530;
extern s32 data_022524F4;
extern s32 data_022524F8;
extern s32 data_02252510;
extern s32 data_022524FC;
extern s32 data_022524D8;
extern s32 data_02252508;

void func_ov03_0222ECBC(Ov03ApEvent *p)
{
    if (p == NULL) {
        return;
    }
    switch (p->type) {
    case 1:
        if (p->result == 0) {
            if (data_022524DC == 4) {
                data_022524DC = 3;
                if (data_02252530) {
                    data_02252530(6, 0);
                }
            } else if (data_022524DC == 6) {
                if (func_0208450C(data_022524F4, data_022524F8, data_02252510) == 3) {
                    return;
                }
                data_022524DC = 3;
                if (data_02252530) {
                    data_02252530(2, 0);
                }
            } else if (data_022524DC == 8) {
                if (func_0208403C(data_022524FC, data_022524D8, data_02252508) == 3) {
                    return;
                }
                data_022524DC = 3;
                if (data_02252530) {
                    data_02252530(2, 0);
                }
            }
        } else {
            data_022524DC = 1;
            if (data_02252530) {
                data_02252530(2, 0);
            }
        }
        break;
    case 3:
        if (p->result == 0) {
            if (data_022524DC == 6) {
                data_022524DC = 5;
                if (data_02252530) {
                    data_02252530(8, 0);
                }
            }
        } else {
            data_022524DC = 3;
            if (data_02252530) {
                data_02252530(9, 0);
            }
        }
        break;
    case 5:
        if (p->result == 0) {
            if (data_022524DC == 8) {
                data_022524DC = 7;
                if (data_02252530) {
                    data_02252530(0xc, 0);
                }
            }
        } else {
            data_022524DC = 3;
            if (data_02252530) {
                data_02252530(0xd, 0);
            }
        }
        break;
    case 4:
        if (p->result == 0) {
            if (data_022524DC == 4) {
                data_022524DC = 3;
                if (data_02252530) {
                    data_02252530(0xa, 0);
                }
            } else if (data_022524DC == 6) {
                if (func_0208450C(data_022524F4, data_022524F8, data_02252510) == 3) {
                    return;
                }
                data_022524DC = 3;
                if (data_02252530) {
                    data_02252530(2, 0);
                }
            } else if (data_022524DC == 2) {
                if (func_02084544() == 3) {
                    return;
                }
                data_022524DC = 3;
                if (data_02252530) {
                    data_02252530(2, 0);
                }
            } else if (data_022524DC == 8) {
                if (func_0208403C(data_022524FC, data_022524D8, data_02252508) == 3) {
                    return;
                }
                data_022524DC = 3;
                if (data_02252530) {
                    data_02252530(2, 0);
                }
            }
        } else {
            data_022524DC = 3;
            if (data_02252530) {
                data_02252530(0xb, 0);
            }
        }
        break;
    case 6:
        if (p->result == 0) {
            if (data_022524DC == 4) {
                data_022524DC = 3;
                if (data_02252530) {
                    data_02252530(0xe, 0);
                }
            } else if (data_022524DC == 6) {
                if (func_0208450C(data_022524F4, data_022524F8, data_02252510) == 3) {
                    return;
                }
                data_022524DC = 3;
                if (data_02252530) {
                    data_02252530(2, 0);
                }
            } else if (data_022524DC == 2) {
                if (func_02084544() == 3) {
                    return;
                }
                data_022524DC = 3;
                if (data_02252530) {
                    data_02252530(2, 0);
                }
            } else if (data_022524DC == 8) {
                if (func_0208403C(data_022524FC, data_022524D8, data_02252508) == 3) {
                    return;
                }
                data_022524DC = 3;
                if (data_02252530) {
                    data_02252530(2, 0);
                }
            } else if (data_022524DC == 7) {
                data_022524DC = 3;
            }
        } else {
            data_022524DC = 3;
            if (data_02252530) {
                data_02252530(0xf, 0);
            }
        }
        break;
    case 2:
        if (p->result == 0) {
            if (data_022524DC == 2) {
                func_02084888();
                data_022524DC = 0;
                if (data_02252530) {
                    data_02252530(0x14, 0);
                }
            }
        } else {
            data_022524DC = 3;
            if (data_02252530) {
                data_02252530(2, 0);
            }
        }
        break;
    case 7:
        if (data_022524DC == 5) {
            if (data_02252530) {
                data_02252530(5, 0);
            }
        }
        break;
    case 8:
        if (data_02252530) {
            data_02252530(4, 0);
        }
        break;
    case 9:
        data_022524DC = 0;
        if (data_02252530) {
            data_02252530(3, 0);
        }
        break;
    case 0:
    default:
        if (data_02252530) {
            data_02252530(1, 0);
        }
        break;
    }
}
