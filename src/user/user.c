#include "sol/module/user.h"
#include "sol/core.h"

int User_Init(SolCore *core)
{
    core->user = calloc(1, sizeof(User));
    if (!core->user)
        return 1;
    return 0;
}

void User_Deinit(SolCore *core)
{
}

void User_Update(SolCore *core)
{
}
