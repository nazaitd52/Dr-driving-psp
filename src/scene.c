#include <pspgu.h>
#include <pspgum.h>
#include "scene.h"

typedef struct {
    float x, y, z;
} DrVertex;

#define V(x,y,z) {x,y,z}

/* Unit cube, authored as independent triangles for reliable PSP GU rendering. */
static const DrVertex cube_vertices[] __attribute__((aligned(16))) = {
    V(-1,-1, 1), V( 1,-1, 1), V( 1, 1, 1), V(-1,-1, 1), V( 1, 1, 1), V(-1, 1, 1),
    V( 1,-1,-1), V(-1,-1,-1), V(-1, 1,-1), V( 1,-1,-1), V(-1, 1,-1), V( 1, 1,-1),
    V(-1,-1,-1), V(-1,-1, 1), V(-1, 1, 1), V(-1,-1,-1), V(-1, 1, 1), V(-1, 1,-1),
    V( 1,-1, 1), V( 1,-1,-1), V( 1, 1,-1), V( 1,-1, 1), V( 1, 1,-1), V( 1, 1, 1),
    V(-1, 1, 1), V( 1, 1, 1), V( 1, 1,-1), V(-1, 1, 1), V( 1, 1,-1), V(-1, 1,-1),
    V(-1,-1,-1), V( 1,-1,-1), V( 1,-1, 1), V(-1,-1,-1), V( 1,-1, 1), V(-1,-1, 1)
};

static void draw_box(float x, float y, float z,
                     float sx, float sy, float sz, unsigned int color)
{
    ScePspFVector3 pos = { x, y, z };
    ScePspFVector3 scale = { sx, sy, sz };
    sceGuColor(color);
    sceGumPushMatrix();
    sceGumTranslate(&pos);
    sceGumScale(&scale);
    sceGumDrawArray(GU_TRIANGLES,
        GU_VERTEX_32BITF | GU_TRANSFORM_3D,
        sizeof(cube_vertices) / sizeof(cube_vertices[0]),
        0, cube_vertices);
    sceGumPopMatrix();
}

void dr_draw_world(float scroll)
{
    int i;
    /* Grass verge and asphalt road. */
    draw_box(0.0f, -0.18f, -48.0f, 42.0f, 0.12f, 62.0f, 0xFF397D43);
    draw_box(0.0f, -0.04f, -48.0f, 4.7f, 0.10f, 62.0f, 0xFF34383D);
    draw_box(-4.95f, 0.00f, -48.0f, 0.18f, 0.12f, 62.0f, 0xFFB8B8B8);
    draw_box( 4.95f, 0.00f, -48.0f, 0.18f, 0.12f, 62.0f, 0xFFB8B8B8);

    /* Dashed center line. */
    for (i = 0; i < 16; ++i) {
        float z = -((float)i * 7.0f + scroll);
        draw_box(0.0f, 0.075f, z, 0.075f, 0.025f, 1.8f, 0xFFE8E5D2);
    }

    /* Simple city blocks on both sides, repeated into the distance. */
    for (i = 0; i < 12; ++i) {
        float z = -((float)i * 9.0f + scroll * 1.3f);
        float h1 = 1.7f + (float)((i * 7) % 4) * 0.55f;
        float h2 = 1.9f + (float)((i * 5) % 5) * 0.42f;
        draw_box(-7.3f, h1, z, 1.8f, h1, 2.7f, 0xFF687C91);
        draw_box( 7.5f, h2, z - 3.0f, 2.0f, h2, 2.5f, 0xFF8C796B);
        draw_box(-7.3f, h1 * 2.0f + 0.12f, z, 1.82f, 0.10f, 2.72f, 0xFFB9C4CC);
        draw_box( 7.5f, h2 * 2.0f + 0.12f, z - 3.0f, 2.02f, 0.10f, 2.52f, 0xFFD0C3B1);
    }
}

void dr_draw_player_car(float x)
{
    /* Low-poly blue sedan with cabin, roof and four dark wheels. */
    draw_box(x, 0.58f, 1.2f, 0.88f, 0.36f, 1.55f, 0xFF245DAB);
    draw_box(x, 1.12f, 1.30f, 0.62f, 0.42f, 0.78f, 0xFF75A9C9);
    draw_box(x, 1.56f, 1.28f, 0.64f, 0.08f, 0.80f, 0xFF245DAB);
    draw_box(x, 0.54f, -0.18f, 0.82f, 0.25f, 0.48f, 0xFF173B69);
    draw_box(x - 0.94f, 0.36f, 0.15f, 0.18f, 0.36f, 0.42f, 0xFF17191C);
    draw_box(x + 0.94f, 0.36f, 0.15f, 0.18f, 0.36f, 0.42f, 0xFF17191C);
    draw_box(x - 0.94f, 0.36f, 1.95f, 0.18f, 0.36f, 0.42f, 0xFF17191C);
    draw_box(x + 0.94f, 0.36f, 1.95f, 0.18f, 0.36f, 0.42f, 0xFF17191C);
    draw_box(x - 0.48f, 0.70f, 2.78f, 0.22f, 0.13f, 0.06f, 0xFFFFFFD5);
    draw_box(x + 0.48f, 0.70f, 2.78f, 0.22f, 0.13f, 0.06f, 0xFFFFFFD5);
}
