#include <nds.h>

int main(void)
{
    // The backdrop is visible across each screen when all layers are disabled.
    videoSetMode(MODE_0_2D);
    videoSetModeSub(MODE_0_2D);
    setBackdropColor(0x7FFF);
    setBackdropColorSub(0x7FFF);
    setBrightness(3, 0);

    disableSleep();
    systemSetBacklightLevel(PM_BACKLIGHT_MAX);

    const int reset_keys = KEY_L | KEY_R | KEY_START | KEY_SELECT;
    bool reset_armed = false;
    for (;;)
    {
        swiWaitForVBlank();
        scanKeys();
        if ((keysHeld() & reset_keys) != reset_keys)
            reset_armed = true;
        else if (reset_armed)
            return 0; // BlocksDS hands off to the loader's bootstub, if present.
    }
}
