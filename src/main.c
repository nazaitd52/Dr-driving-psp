#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspgu.h>
#include <pspgum.h>
#include <math.h>
#include <string.h>

PSP_MODULE_INFO("DrDriving", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

#define BUF_WIDTH 512
#define SCR_WIDTH 480
#define SCR_HEIGHT 272
#define PI 3.14159265358979323846f

typedef struct {
    unsigned int color;
    float x, y, z;
} Vertex;

static unsigned int __attribute__((aligned(16))) list[262144];

static const Vertex cubeVertices[] = {
    /* front */
    {0xFF2020D0, -1,-1, 1}, {0xFF2020D0, 1,-1, 1}, {0xFF2020D0, 1, 1, 1},
    {0xFF2020D0, -1,-1, 1}, {0xFF2020D0, 1, 1, 1}, {0xFF2020D0, -1, 1, 1},
    /* back */
    {0xFF2020D0, 1,-1,-1}, {0xFF2020D0, -1,-1,-1}, {0xFF2020D0, -1, 1,-1},
    {0xFF2020D0, 1,-1,-1}, {0xFF2020D0, -1, 1,-1}, {0xFF2020D0, 1, 1,-1},
    /* left */
    {0xFF2020D0, -1,-1,-1}, {0xFF2020D0, -1,-1, 1}, {0xFF2020D0, -1, 1, 1},
    {0xFF2020D0, -1,-1,-1}, {0xFF2020D0, -1, 1, 1}, {0xFF2020D0, -1, 1,-1},
    /* right */
    {0xFF2020D0, 1,-1, 1}, {0xFF2020D0, 1,-1,-1}, {0xFF2020D0, 1, 1,-1},
    {0xFF2020D0, 1,-1, 1}, {0xFF2020D0, 1, 1,-1}, {0xFF2020D0, 1, 1, 1},
    /* top */
    {0xFF2020D0, -1, 1, 1}, {0xFF2020D0, 1, 1, 1}, {0xFF2020D0, 1, 1,-1},
    {0xFF2020D0, -1, 1, 1}, {0xFF2020D0, 1, 1,-1}, {0xFF2020D0, -1, 1,-1},
    /* bottom */
    {0xFF2020D0, -1,-1,-1}, {0xFF2020D0, 1,-1,-1}, {0xFF2020D0, 1,-1, 1},
    {0xFF2020D0, -1,-1,-1}, {0xFF2020D0, 1,-1, 1}, {0xFF2020D0, -1,-1, 1}
};

static float carX = 0.0f;
static float carZ = 0.0f;
static float speed = 0.0f;
static float heading = 0.0f;

static void drawCube(float x, float y, float z,
                     float sx, float sy, float sz,
                     unsigned int color)
{
    sceGumPushMatrix();
    ScePspFVector3 pos = { x, y, z };
    ScePspFVector3 scale = { sx, sy, sz };
    sceGumTranslate(&pos);
    sceGumScale(&scale);

    /* The vertex colors are overridden by the material color below. */
    sceGuColor(color);
    sceGumDrawArray(GU_TRIANGLES,
        GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_3D,
        36, NULL, cubeVertices);
    sceGumPopMatrix();
}

static void drawRoad(void)
{
    int i;
    drawCube(0.0f, -0.18f, -35.0f, 6.0f, 0.18f, 65.0f, 0xFF343434);
    drawCube(-6.7f, -0.12f, -35.0f, 0.7f, 0.12f, 65.0f, 0xFF777777);
    drawCube(6.7f, -0.12f, -35.0f, 0.7f, 0.12f, 65.0f, 0xFF777777);

    for (i = 0; i < 18; ++i) {
        float z = -((float)i * 7.0f) - 2.0f;
        drawCube(0.0f, 0.025f, z, 0.09f, 0.025f, 1.8f, 0xFFE8E8E8);
    }

    drawCube(-5.65f, 0.025f, -35.0f, 0.07f, 0.025f, 65.0f, 0xFFEEEEEE);
    drawCube(5.65f, 0.025f, -35.0f, 0.07f, 0.025f, 65.0f, 0xFFEEEEEE);
}

static void drawCity(void)
{
    int i;
    for (i = 0; i < 12; ++i) {
        float z = -12.0f - (float)i * 10.0f;
        float h1 = 3.0f + (float)((i * 7) % 5);
        float h2 = 4.0f + (float)((i * 3) % 6);

        drawCube(-9.0f, h1, z, 2.0f, h1, 3.5f,
                 (i & 1) ? 0xFF7C8792 : 0xFF9B8C7A);
        drawCube(9.0f, h2, z - 4.0f, 2.0f, h2, 3.0f,
                 (i & 1) ? 0xFF8A927D : 0xFF7C8792);
        drawCube(-9.0f, h1 * 1.35f, z, 2.03f, 0.12f, 3.53f, 0xFF454B55);
        drawCube(9.0f, h2 * 1.35f, z - 4.0f, 2.03f, 0.12f, 3.03f, 0xFF454B55);
    }
}

static void drawCar(void)
{
    /* Car body, cabin, and four simple dark wheels. */
    drawCube(carX, 0.65f, carZ, 0.95f, 0.42f, 1.65f, 0xFF20A8E8);
    drawCube(carX, 1.22f, carZ - 0.25f, 0.68f, 0.38f, 0.78f, 0xFFB8D8E8);
    drawCube(carX - 0.91f, 0.35f, carZ + 0.9f, 0.18f, 0.32f, 0.35f, 0xFF171717);
    drawCube(carX + 0.91f, 0.35f, carZ + 0.9f, 0.18f, 0.32f, 0.35f, 0xFF171717);
    drawCube(carX - 0.91f, 0.35f, carZ - 0.9f, 0.18f, 0.32f, 0.35f, 0xFF171717);
    drawCube(carX + 0.91f, 0.35f, carZ - 0.9f, 0.18f, 0.32f, 0.35f, 0xFF171717);
}

static void updateGame(void)
{
    SceCtrlData pad;
    float steer = 0.0f;
    sceCtrlPeekBufferPositive(&pad, 1);

    if (pad.Buttons & PSP_CTRL_LEFT)  steer -= 1.0f;
    if (pad.Buttons & PSP_CTRL_RIGHT) steer += 1.0f;

    if (pad.Buttons & PSP_CTRL_CROSS)
        speed += 0.012f;
    else
        speed *= 0.985f;

    if (pad.Buttons & PSP_CTRL_SQUARE)
        speed *= 0.94f;

    if (speed > 0.42f) speed = 0.42f;
    if (speed < 0.0f) speed = 0.0f;

    heading += steer * 0.018f * (0.25f + speed * 2.0f);
    if (heading > 0.65f) heading = 0.65f;
    if (heading < -0.65f) heading = -0.65f;

    carX += sinf(heading) * speed;
    carZ -= cosf(heading) * speed;

    if (carX < -4.7f) carX = -4.7f;
    if (carX > 4.7f) carX = 4.7f;
}

int main(void)
{
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    sceGuInit();
    sceGuStart(GU_DIRECT, list);
    sceGuDrawBuffer(GU_PSM_8888, (void *)0, BUF_WIDTH);
    sceGuDispBuffer(SCR_WIDTH, SCR_HEIGHT, (void *)0x88000, BUF_WIDTH);
    sceGuDepthBuffer((void *)0x110000, BUF_WIDTH);
    sceGuOffset(2048 - (SCR_WIDTH / 2), 2048 - (SCR_HEIGHT / 2));
    sceGuViewport(2048, 2048, SCR_WIDTH, SCR_HEIGHT);
    sceGuDepthRange(65535, 0);
    sceGuScissor(0, 0, SCR_WIDTH, SCR_HEIGHT);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDepthFunc(GU_GEQUAL);
    sceGuEnable(GU_DEPTH_TEST);
    sceGuFrontFace(GU_CW);
    sceGuShadeModel(GU_SMOOTH);
    sceGuEnable(GU_CULL_FACE);
    sceGuEnable(GU_CLIP_PLANES);
    sceGuFinish();
    sceGuSync(0, 0);
    sceGuDisplay(GU_TRUE);

    while (1) {
        ScePspFVector3 camera = { carX, 5.2f, carZ + 8.5f };
        ScePspFVector3 target = { carX, 0.7f, carZ - 8.0f };
        ScePspFVector3 up = { 0.0f, 1.0f, 0.0f };

        updateGame();

        sceGuStart(GU_DIRECT, list);
        sceGuClearColor(0xFF9CCBE8);
        sceGuClearDepth(0);
        sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);

        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();
        sceGumPerspective(55.0f, 16.0f / 9.0f, 0.5f, 250.0f);

        sceGumMatrixMode(GU_VIEW);
        sceGumLoadIdentity();
        sceGumLookAt(&camera, &target, &up);

        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();

        drawCube(0.0f, -0.55f, -35.0f, 80.0f, 0.25f, 100.0f, 0xFF4F8B45);
        drawRoad();
        drawCity();
        drawCar();

        sceGuFinish();
        sceGuSync(0, 0);
        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();

        {
            SceCtrlData pad;
            sceCtrlPeekBufferPositive(&pad, 1);
            if (pad.Buttons & PSP_CTRL_START)
                break;
        }
    }

    sceGuTerm();
    sceKernelExitGame();
    return 0;
}
