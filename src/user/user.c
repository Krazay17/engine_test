#include "sol/module/user.h"
#include "sol/module/world.h"
#include "sol/module/gfx.h"
#include "sol/core.h"

int User_Init(SolCore *core)
{
    core->user = calloc(1, sizeof(User));
    if (!core->user)
        return 1;
    return 0;
}

void User_Deinit(User *self)
{
}

void User_Update(SolCore *core)
{
}

void User_Render(SolCore *core, float alpha)
{
    GfxRect rect[1] = {{.rect = (vec4){0, 0, 100, 100}, .color = (vec4){1.0f, 1.0f, 1.0f, 1.0f}}};
    Gfx_Draw_Rectangle(core->gfx->ctx, rect, 1);
}

World *User_GetWorld(SolCore *core)
{
    if (core->user->view_world < 0)
        return NULL;
    return Core_World_Get(core, core->user->view_world);
}
