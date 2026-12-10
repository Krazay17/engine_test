#include "sol/module/components.h"
#include <stdio.h>

void Cmd_SetWishdir(ScCmd *cmd, u32 action_mask, float yaw, bool two_d)
{
    vec3 look_dir  = (vec3){-sin(yaw), 0.0f, -cos(yaw)};
    vec3 right_dir = (vec3){cos(yaw), 0.0f, -sin(yaw)};
    if(two_d)
    {
        look_dir = (vec3){0,-1,0};
        right_dir = (vec3){1,0,0};
    }

    cmd->wishdir = (vec3){0.0f, 0.0f, 0.0f};
    if (action_mask & (1u << SOLACTION_UP))
        cmd->wishdir = vec3add(cmd->wishdir, look_dir);
    if (action_mask & (1u << SOLACTION_DOWN))
        cmd->wishdir = vec3sub(cmd->wishdir, look_dir);
    if (action_mask & (1u << SOLACTION_RIGHT))
        cmd->wishdir = vec3add(cmd->wishdir, right_dir);
    if (action_mask & (1u << SOLACTION_LEFT))
        cmd->wishdir = vec3sub(cmd->wishdir, right_dir);
    float len_sq = vec3dot(cmd->wishdir, cmd->wishdir);
    if (len_sq > 0.0f)
        cmd->wishdir = vec3nrm(cmd->wishdir);

    if (action_mask & SOLACTION_JUMP)
        cmd->wants_jump = true;
}