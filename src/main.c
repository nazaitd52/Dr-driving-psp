#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <stdio.h>

PSP_MODULE_INFO("DrDrivingTest", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int main(void)
{
    SceCtrlData pad;
    pspDebugScreenInit();
    pspDebugScreenSetTextColor(0xFFFFFFFF);
    pspDebugScreenPrintf("DR. DRIVING PSP - DISPLAY TEST\n\n");
    pspDebugScreenPrintf("If you can read this, EBOOT and basic display work.\n");
    pspDebugScreenPrintf("Press buttons; START exits.\n\n");

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_DIGITAL);

    while (1) {
        sceCtrlPeekBufferPositive(&pad, 1);
        pspDebugScreenSetXY(0, 7);
        pspDebugScreenPrintf("Buttons: 0x%08X       ", pad.Buttons);
        if (pad.Buttons & PSP_CTRL_START)
            break;
        sceKernelDelayThread(10000);
    }

    sceKernelExitGame();
    return 0;
}
