#ifndef SHARED_ARM9_GAME_I_H
#define SHARED_ARM9_GAME_I_H
/* Functions of the arm9 module that the queues O8 and O9 of merge wave 3 call across files and arm9_game.h, _b to _h do not
   declare, in address order. From the definition, the ROM code of the function and of all callers.
   "lost" = the definition in src misses a parameter or the result that the ROM passes on. K3 = a caller in src hands over
   another number of arguments. GUESS = not proven. The types in the comments stand in structs_h.h. */
#include "types.h"
#include "shared/structs_h.h"

/* ---- Called by O8 ---- */

void sub_02061958(u32 i, u32 flags); /* the partner of 02061A00 */
void sub_020641b4(s32 x, s32 w, s32 h); /* 020D11E8 hands over an s32 unextended = wide; the cut in 02040324 is that caller's own */
void sub_02064224(s32 x, s32 w, s32 h);
/* Sprite number i of the main screen, then of the other one. i is a word in all six: 020D1214, 020D1234 and 020D1274 hand on their own
   second parameter unextended; the cut to u16 in 020403B4 to 02041528 is that of the script value 02049800 */
void sub_02064294(s32 i);
void sub_020642b0(s32 i);
void sub_020642cc(s32 i);
void sub_020642e8(s32 i);
void sub_02066cb4(s32 i);
void sub_02066cc4(s32 i);
u8 sub_0207c0f8(s32 i); /* the partner of 0207C0BC */
void sub_0207d820(void);

s32 sub_020cc948(s32 a, s32 b); /* 1 = the two differ by 1 at most */

/* Called by arm9 0204xxxx and overlay 9; farm: SaveFarm */
s32 sub_020cd184(void); /* sets up the next farm; result: its place. 02044F70 cuts the result itself = wide */
s32 sub_020cd310(void *farm, s32 what); /* 1 = the farm can be extended. what: 0 members, 1 space (constants) */
s32 sub_020cd38c(void *farm, s32 what); /* extends it */
s32 sub_020cd41c(void *farm, s32 n); /* n: ov09 02283FD4 loads a word */
s32 sub_020cd480(void *farm, s32 n); /* the same */
void *sub_020ce7ec(u16 i); /* row of the table of places. i: ROM narrow 2 of 2 */
void *sub_020cea54(s32 i); /* price of a thing, 0xc bytes; the body compares i signed (blt), like its neighbours 020CEA24 and 020CEA84 */

s32 sub_020d13cc(s32 sub, u16 a, s16 x, s16 y); /* definition void with four s32; the ROM extends a, 020CFB40 uses the result */

/* ---- S14, S15, S16: the scenes of the wireless menu, from the definitions ---- */

/* The five operations of a connection, bound by 020D5AA4: 0 = local wireless, 1 = Nintendo Wi-Fi Connection; and the task that draws */
void sub_020d5aa4(s32 a);
void sub_020d5b40(s32 a, s32 b, s32 c);
s32 sub_020d5b58(void);
void sub_020d5b70(s32 a);
void sub_020d5b88(void);
s32 sub_020d5ba0(void);
void sub_020d5bb8(void); /* task */
void sub_020d5bc8(void);

void sub_020d8e5c(void);
void sub_020d8e94(void);

/* Pairs of the tables 0212EC40 and 0212EC88 (020D5C40): the first starts a step, the second returns 1 when it is over */
void sub_020d90f8(void);
s32 sub_020d9140(void);
void sub_020d9758(void);
s32 sub_020d9854(void);
void sub_020e0ae0(void);
s32 sub_020e0b20(void);
void sub_020e1630(void);
s32 sub_020e1670(void);
void sub_020e1998(void);
s32 sub_020e19d8(void);
void sub_020e1d0c(void);
s32 sub_020e1de8(void);
void sub_020e1f80(void);
s32 sub_020e1fd8(void);
void sub_020e2078(void);
s32 sub_020e20b8(void);
void sub_020e23ec(void);
s32 sub_020e24f4(void);
void sub_020e3814(void);
s32 sub_020e3854(void);
void sub_020e3bc8(void);
s32 sub_020e3cb0(void);
void sub_020e3e48(void);
s32 sub_020e3e84(void);

void sub_020e3f80(s32 a); /* 020E38A8 starts it and asks 020E3FD0 whether it is over */
s32 sub_020e3fd0(void);

/* ---- O9: wireless helper of the SDK (WH), 020DA278 to 020DBD54, a file of its own. Only the
   functions of local wireless (020DE5B8 to 020DF35C) call it. Names from the SDK ---- */

/* WH_StartScan. callback: void (void *bssDesc). address: three halfwords (MAC address), read. channel: 0 = all */
s32 sub_020da94c(void *callback, const void *address, u16 channel);
s32 sub_020dace0(void); /* WH_EndScan */
void sub_020db438(u32 ggid); /* WH_SetGgid */
u16 sub_020db448(void); /* WH_GetBitmap: one bit per console */
s32 sub_020db458(void); /* WH_GetSystemState: 0 = stop, 1 = idle, 2 = scanning, 5 = data sharing, 9 = error (definition u32) */
s32 sub_020db468(void); /* WH_GetLastError (definition u32) */
void sub_020db478(void *bssDesc); /* WH_PrintBssDesc: empty; lost parameter, 020DE6F0 hands it over */
s32 sub_020db47c(void); /* WH_StartMeasureChannel */
u16 sub_020db6c4(void); /* WH_GetMeasureChannel */
s32 sub_020db800(void); /* WH_Initialize */
s32 sub_020db918(s32 mode, u16 tgid, u16 channel); /* WH_ParentConnect; definition s16, both values come from u16 functions */
s32 sub_020dba2c(s32 mode, const void *bssDesc); /* WH_ChildConnect: copies 0xc0 bytes */
u16 *sub_020dbb2c(u16 aid); /* WH_GetSharedDataAdr; lost result. 020DF35C counts aid in a u16 */
s32 sub_020dbb4c(const void *data); /* WH_StepDS; K3: 020DF35C hands over the result of 020DE5A4 */
void sub_020dbc10(void); /* WH_Finalize */
s32 sub_020dbd54(void); /* WH_End */

/* ---- O9: session, 020DBDA0 to 020DD264. Further lines in arm9_game_h.h, arm9_game_f.h (020DBF34, 020DC018), arm9_game_c.h
   and arm9_game_g.h (020DCA74, 020DC844) ---- */

void *sub_020dbda0(u32 size, s32 align); /* block of the main heap, cleared */
void sub_020dbe10(void *block);
void sub_020dbe38(s32 id); /* makes the session; K3: 020DD26C leaves its own parameter in r0 */
void sub_020dbe7c(void); /* the update of the task 020DD2C4 */
void sub_020dbebc(void);

/* Transfer in parts of 0x40 bytes, object 021FA878 */
void sub_020dc448(u8 id);
void sub_020dc478(void);
void sub_020dc4a4(void);
void sub_020dc4ec(void);
s32 sub_020dc528(const void *src, s32 size, s32 tag); /* 1 = accepted */
void sub_020dc5a4(void *dst, u32 size, void *done); /* done: void (u32 id, s32 tag, u32 total) */
s32 sub_020dc5d0(void *packet, s32 step, const void *name); /* fills a WirelessPacket; name: FriendName or 0 */
s32 sub_020dc72c(const void *packet); /* takes a WirelessPacket; 1 = all parts are here. K3: 020DF844 hands over the result of 020DE570 */
s32 sub_020dc81c(void); /* 0, 2 or 3 = error of the last packet. Definition u8 (ldrb); both callers compare the result signed */

void sub_020dd0ac(FriendName *name, const void *text, u8 length, u8 kind); /* fills name; length: ROM narrow 1 of 1, kind: a loaded byte */
void sub_020dd0f8(const void *src, void *dst); /* copies a FriendName. K3: 020DD684, 020DEC7C hand over their own second parameter */
s32 sub_020dd108(FriendName a, FriendName b); /* 1 = equal. Its C stands in src under 020DD10C, behind the push of r0 to r3 */
void sub_020dd19c(void *state, u32 size); /* WirelessState: makes its buffer */
void sub_020dd21c(void *state);
void *sub_020dd25c(void *state); /* the buffer (definition s32) */
s32 sub_020dd264(void *state); /* its size */

/* ---- O9: the two kinds of session, 020DD26C to 020DF96C ---- */

void sub_020dd26c(s32 id); /* makes the session and its two tasks; called by 02000C34. Lost parameter, r0 goes on to 020DBE38 */
const void *sub_020dd364(void); /* WirelessInterface 0212F84C */
const void *sub_020de564(void); /* WirelessInterface 0212F914 */

#endif
