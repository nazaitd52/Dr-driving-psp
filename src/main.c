#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspctrl.h>
#include <pspgum.h>
#include "scene.h"

PSP_MODULE_INFO("DrDrivingPSP", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define BUFFER_WIDTH 512

static unsigned int __attribute__((aligned(16))) display_list[262144];

int main(void)
{
    SceCtrlData pad;
    float car_x = 0.0f;
    float speed = 0.0f;
    float road_scroll = 0.0f;

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_DIGITAL);

    sceGuInit();
    sceGuStart(GU_DIRECT, display_list);
    sceGuDrawBuffer(GU_PSM_8888, (void *)0, BUFFER_WIDTH);
    sceGuDispBuffer(SCREEN_WIDTH, SCREEN_HEIGHT, (void *)0x88000, BUFFER_WIDTH);
    sceGuDepthBuffer((void *)0x110000, BUFFER_WIDTH);
    sceGuOffset(2048 - (SCREEN_WIDTH / 2), 2048 - (SCREEN_HEIGHT / 2));
    sceGuViewport(2048, 2048, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuScissor(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuEnable(GU_DEPTH_TEST);
    sceGuDepthFunc(GU_GEQUAL);
    sceGuDepthMask(GU_FALSE);
    sceGuFrontFace(GU_CW);
    sceGuShadeModel(GU_SMOOTH);
    sceGuDisable(GU_CULL_FACE);
    sceGuEnable(GU_CLIP_PLANES);
    sceGuClearColor(0xFF87B9E8);
    sceGuClearDepth(0);
    sceGuFinish();
    sceGuSync(0, 0);
    sceGuDisplay(GU_TRUE);

    while (1) {
        sceCtrlPeekBufferPositive(&pad, 1);
        if (pad.Buttons & PSP_CTRL_START)
            break;

        if (pad.Buttons & PSP_CTRL_LEFT)  car_x -= 0.055f;
        if (pad.Buttons & PSP_CTRL_RIGHT) car_x += 0.055f;
        if (pad.Buttons & PSP_CTRL_CROSS) speed += 0.0018f;
        else speed -= 0.0009f;
        if (pad.Buttons & PSP_CTRL_SQUARE) speed -= 0.0030f;

        if (speed < 0.0f) speed = 0.0f;
        if (speed > 0.22f) speed = 0.22f;
        if (car_x < -2.7f) car_x = -2.7f;
        if (car_x >  2.7f) car_x =  2.7f;
        road_scroll += speed;
        if (road_scroll > 12.0f) road_scroll -= 12.0f;

        sceGuStart(GU_DIRECT, display_list);
        sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);

        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();
        sceGumPerspective(55.0f, 16.0f / 9.0f, 0.5f, 160.0f);

        sceGumMatrixMode(GU_VIEW);
        sceGumLoadIdentity();
        {
            ScePspFVector3 eye = { car_x * 0.30f, 4.2f, 8.5f };
            ScePspFVector3 center = { car_x * 0.10f, 0.4f, -8.0f };
            ScePspFVector3 up = { 0.0f, 1.0f, 0.0f };
            sceGumLookAt(&eye, &center, &up);
        }

        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();
        dr_draw_world(road_scroll);
        dr_draw_player_car(car_x);

        sceGuFinish();
        sceGuSync(0, 0);
        sceGuSwapBuffers();
        sceDisplayWaitVblankStart();
    }

    sceGuDisplay(GU_FALSE);
    sceGuTerm();
    sceKernelExitGame();
    return 0;
}
