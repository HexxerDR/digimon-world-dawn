/* arm9 0x020D3A04-0x020D3BD0, 10 functions: LinkDialog_, the dialog window of the wireless screens, and a friend code typed as
 * letters. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/sound.h"
#include "shared/text.h"
#include "shared/wireless.h"

/* ---- constants ---- */

enum {
    LINK_DIALOG_SUB = 1,        /* LinkDialogStyle.flags: on the sub screen, else main screen */
    FRIEND_CODE_DIGITS = 12
};

/* ---- types ---- */

/* how the next dialog is shown */
typedef struct {
    u8 textTable;               /* LINK_TEXTS_ */
    s8 paletteSlot;
    s8 spritePriority;
    u8 flags;                   /* LINK_DIALOG_SUB */
} LinkDialogStyle;

/* ---- the functions of this file ---- */

void LinkDialog_Open(u16 textId, s32 choice, u16 flags);

/* ---- tables and variables ---- */

/* 0x0212EB50 "ERR", shown if no text table is chosen */
u16 gLinkDialogErrorText[4] = {LETTER_A + ('E' - 'A'), LETTER_A + ('R' - 'A'), LETTER_A + ('R' - 'A'), LETTER_END};

/* 0x021F8154 */
LinkDialogStyle gLinkDialogStyle;

/* ---- functions ---- */

/* 0x020D3A04 Opens the dialog window with a text. choice: the answer that the cursor starts on, LINK_DIALOG_NO_QUESTION = only a text;
 * flags: DIALOG_ */
void LinkDialog_Open(u16 textId, s32 choice, u16 flags)
{
    u16 *text;

    if ((gLinkDialogStyle.flags & LINK_DIALOG_SUB) == 0) {
        flags |= DIALOG_MAIN;
    }
    if (choice == LINK_DIALOG_NO_QUESTION) {
        flags |= DIALOG_NO_QUESTION;
    }
    if (gLinkDialogStyle.textTable == LINK_TEXTS_WIRELESS) {
        text = Wireless_GetText(textId);
    } else if (gLinkDialogStyle.textTable == LINK_TEXTS_SYSTEM) {
        text = Text_GetSystemText(textId);
    } else {
        text = gLinkDialogErrorText;
    }
    Dialog_Open(text, choice, gLinkDialogStyle.paletteSlot, gLinkDialogStyle.spritePriority, flags);
}

/* 0x020D3A8C Screen and places of the dialogs from now on. sub: 1 = sub screen, 0 = main screen */
void LinkDialog_SetStyle(u8 sub, u8 spritePriority, u8 paletteSlot)
{
    gLinkDialogStyle.flags = sub;
    gLinkDialogStyle.spritePriority = spritePriority;
    gLinkDialogStyle.paletteSlot = paletteSlot;
}

/* 0x020D3AA4 Where the text numbers count from now on: LINK_TEXTS_ */
void LinkDialog_SetTextTable(u8 textTable)
{
    gLinkDialogStyle.textTable = textTable;
}

/* 0x020D3AB4 Opens a dialog of the usual size; choice as in LinkDialog_Open */
void LinkDialog_Show(u16 textId, s32 choice)
{
    LinkDialog_Open(textId, choice, 0);
}

/* 0x020D3AC4 The same with a wider text */
void LinkDialog_ShowWide(u16 textId, s32 choice)
{
    LinkDialog_Open(textId, choice, DIALOG_WIDE_TEXT);
}

/* 0x020D3AD4 The same with a window as wide as the screen */
void LinkDialog_ShowFull(u16 textId, s32 choice)
{
    LinkDialog_Open(textId, choice, DIALOG_FULL_WIDTH);
}

/* 0x020D3AE4 Answer of the dialog, ANSWER_WAITING while there is none. canCancel: 1 = the B button says no */
s32 LinkDialog_GetAnswer(s32 canCancel)
{
    s32 answer = Dialog_GetAnswer();

    if (canCancel == 1 && (Keys_Pressed() & KEY_B) != 0) {
        Sound_PlayEffect(SOUND_CANCEL);
        answer = ANSWER_NO;
    }
    if (answer == ANSWER_WAITING) {
        answer = ANSWER_WAITING;    /* does nothing, but the ROM has it */
    }
    return answer;
}

/* 0x020D3B28 1 while the window of the dialog opens or closes */
s32 LinkDialog_IsMoving(void)
{
    return Dialog_IsWindowMoving();
}

/* 0x020D3B34 Closes the dialog */
void LinkDialog_Close(void)
{
    Dialog_Close();
}

/* 0x020D3B40 Friend code out of twelve digits in letters of the game. Stops at the first letter that is no digit; what is missing then
 * counts as zeros. */
unsigned long long FriendCode_FromLetters(u16 *letters)
{
    unsigned long long code = 0;
    unsigned long long placeValue = 100000000000ULL;
    s32 i;

    for (i = 0; i < FRIEND_CODE_DIGITS; i++) {
        u16 letter = letters[i];
        if (letter == LETTER_END || letter < LETTER_ZERO || letter > LETTER_ZERO + 9) {
            break;
        }
        code += placeValue * (unsigned long long)(letter - LETTER_ZERO);
        placeValue /= 10;
    }
    return code;
}
