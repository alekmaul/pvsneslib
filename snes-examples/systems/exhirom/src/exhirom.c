/*---------------------------------------------------------------------------------


     snes exhirom demo
    -- alekmaul


---------------------------------------------------------------------------------*/
#include <snes.h>

extern char lowtext, hightext;      // data.asm

typedef union { void *p; u16 w[2]; } ptr_u;

typedef struct
{
    u16 magic;        // 0x5A3C once the SRAM has been initialized
    u16 boots;        // incremented at each start: proves the SRAM is kept
    u16 pattern[4];   // values that change with boots
} SaveData;

SaveData sav, chk;

//---------------------------------------------------------------------------------
u16 bank_of(void *p)
{
    ptr_u u;
    u.p = p;
    return u.w[1];
}

//---------------------------------------------------------------------------------
void sram_test(void)
{
    u16 i, ok;

    consoleLoadSram((u8 *)&sav, sizeof(SaveData));
    if (sav.magic != 0x5A3C)
    {
        sav.magic = 0x5A3C;
        sav.boots = 0;
        consoleDrawText(1, 13, "SRAM EMPTY, INITIALIZED");
    }
    else
        consoleDrawText(1, 13, "SRAM FOUND");

    // write, then read back into another variable
    sav.boots++;
    for (i = 0; i < 4; i++)
        sav.pattern[i] = (0x1111 * (i + 1)) ^ sav.boots;
    consoleCopySram((u8 *)&sav, sizeof(SaveData));
    consoleLoadSram((u8 *)&chk, sizeof(SaveData));

    ok = (chk.magic == sav.magic) && (chk.boots == sav.boots);
    for (i = 0; i < 4; i++)
        if (chk.pattern[i] != sav.pattern[i])
            ok = 0;

    if (ok)
        consoleDrawText(1, 14, "SRAM OK, BOOT %d", chk.boots);
    else
        consoleDrawText(1, 14, "SRAM KO");
}

//---------------------------------------------------------------------------------
int main(void)
{
    consoleInitDefaultText(0);

    consoleDrawText(10, 1, "EXHIROM TEST");

    // %s: reads the text through its 24-bit pointer; also checks the constants of the library (vsprintf), compiled with tcc -X
    consoleDrawText(1, 4, "%s", &lowtext);
    consoleDrawText(1, 5, "BANK %x", bank_of(&lowtext));
    consoleDrawText(1, 7, "%s", &hightext);
    consoleDrawText(1, 8, "BANK %x", bank_of(&hightext));

    // %d: number formatting
    consoleDrawText(1, 10, "NUMBERS %d %d", 1234, -567);
    
    // sram test
    sram_test();

    bgSetGfxPtr(0, 0x3000);
    bgSetMapPtr(0, 0x6800, SC_32x32);
    setMode(BG_MODE1, 0);
    bgSetDisable(1);
    bgSetDisable(2);
    setScreenOn();

    while (1)
    {
        WaitForVBlank();
    }
    return 0;
}