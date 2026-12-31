#include "types.h"

typedef struct {
    u8 pad0[0xc];
    s32 state;          /* 0x0c */
    u8 pad10[0x18];
    s32 angle;          /* 0x28: degrees, -90..90 */
    u8 pad2c[0x10];
    s32 speed;          /* 0x3c: tenths of a degree */
} Work02286034;

typedef struct {
    s16 h0;
    s16 x;
    s16 y;
} Place02286034;

typedef struct {
    s16 h0;
    s16 x;              /* integer half of a 16.16 position */
    s16 h4;
    s16 y;
} Actor02286034;

extern Work02286034 g_02296D70;

extern double sub_0202541c(double);     /* sin */
extern void sub_021FC63C(s32, s32);
extern s32 sub_020306DC(s32);
extern Place02286034 *sub_0208020C(u16);
extern void sub_021FC7D0(u16 id, s32 x, s32 y, s32, s32, s32, s32, s32, s32);
extern Actor02286034 *sub_021FD930(s32, s32);
extern void sub_021FD8F4(s32, s32, s32);
extern void sub_021FEC18(s32, s32, s32);
extern void sub_02061C68(void);
extern void sub_021FD070(s32);

#define PI 3.14159265f
#define SIN_DEG(deg) ((float)sub_0202541c(PI * (deg) / 180.0f))

s32 func_ov08_02286034(s32 a, s32 b)
{
    s32 angle = g_02296D70.angle;
    s32 xa = 128.0f + 256.0f * SIN_DEG(angle);
    s32 xb = 128.0f + 256.0f * SIN_DEG(angle);
    Place02286034 *place;
    Actor02286034 *actor;
    s32 id;
    s32 speed = g_02296D70.speed;

    g_02296D70.angle += speed / 10;
    if (speed < 100) {
        g_02296D70.speed = speed + 1;
    }

    if (b != -1) {
        if (g_02296D70.state == 0) {
            sub_021FC63C(0x200, -1);
            g_02296D70.state++;
        } else if (g_02296D70.state == 1) {
            id = sub_020306DC(a);
            place = sub_0208020C(id);
            if (place != 0) {
                sub_021FC7D0(id, xa + place->x, place->y + 0x38, 0, 0, 0, 0, 0, 0);
                sub_021FD8F4(0, 0x10, 0);
                sub_021FEC18(0, 0, 0);
            }
            g_02296D70.state++;
        } else if (g_02296D70.state == 2) {
            place = sub_0208020C(sub_020306DC(a));
            if (place != 0) {
                actor = sub_021FD930(0, 0);
                if (actor != 0) {
                    actor->x = xa + place->x;
                    actor->y = place->y + 0x38;
                }
                if (g_02296D70.angle > 90) {
                    sub_02061C68();
                    sub_021FD070(0);
                    g_02296D70.state++;
                    g_02296D70.angle = -90;
                }
            }
        } else if (g_02296D70.state == 3) {
            id = sub_020306DC(b);
            place = sub_0208020C(id);
            if (place != 0) {
                sub_021FC7D0(id, xb + place->x, place->y + 0x38, 0, 0, 0, 0, 0, 0);
                sub_021FD8F4(0, 0x10, 0);
                sub_021FEC18(0, 0, 0);
            }
            g_02296D70.state++;
        } else if (g_02296D70.state == 4) {
            place = sub_0208020C(sub_020306DC(b));
            if (place != 0) {
                actor = sub_021FD930(0, 0);
                if (actor != 0) {
                    actor->x = xb + place->x;
                    actor->y = place->y + 0x38;
                }
                if (g_02296D70.angle > 90) {
                    sub_02061C68();
                    sub_021FD070(0);
                    g_02296D70.state = 1;
                    g_02296D70.angle = -90;
                }
            }
        }
    } else {
        if (g_02296D70.state == 0) {
            sub_021FC63C(0x200, -1);
            g_02296D70.angle = -90;
            g_02296D70.speed = 100;
            g_02296D70.state++;
        } else if (g_02296D70.state == 1) {
            id = sub_020306DC(a);
            place = sub_0208020C(id);
            if (place != 0) {
                s32 x = 128.0f * SIN_DEG(g_02296D70.angle);

                sub_021FC7D0(id, x + place->x, place->y + 0x90, 0, 0, 0, 0, 0, 0);
                sub_021FD8F4(0, 0x10, 0);
                sub_021FEC18(0, 2, 0);
            }
            g_02296D70.state++;
        } else if (g_02296D70.state == 2) {
            s32 x;

            if (g_02296D70.angle < 90) {
                g_02296D70.angle++;
            } else {
                g_02296D70.angle = 90;
            }
            place = sub_0208020C(sub_020306DC(a));
            x = 128.0f * SIN_DEG(g_02296D70.angle);
            actor = sub_021FD930(0, 0);
            if (actor != 0) {
                actor->x = x + place->x;
                actor->y = place->y + 0x38;
            }
        }
    }
    return 0;
}

