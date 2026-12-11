#include "sol/module/components.h"
#include <stdio.h>

void Cmd_SetAction(ScCmd *cmd, u32 action_mask, float yaw)
{
    vec3 look_dir  = (vec3){-sin(yaw), 0.0f, -cos(yaw)};
    vec3 right_dir = (vec3){cos(yaw), 0.0f, -sin(yaw)};

    cmd->wishdir = (vec3){0.0f, 0.0f, 0.0f};
    if (action_mask & (1u << SOLACTION_FWD))
        cmd->wishdir = vec3add(cmd->wishdir, look_dir);
    if (action_mask & (1u << SOLACTION_BWD))
        cmd->wishdir = vec3sub(cmd->wishdir, look_dir);
    if (action_mask & (1u << SOLACTION_RIGHT))
        cmd->wishdir = vec3add(cmd->wishdir, right_dir);
    if (action_mask & (1u << SOLACTION_LEFT))
        cmd->wishdir = vec3sub(cmd->wishdir, right_dir);
    cmd->wishdir = vec3nrm(cmd->wishdir);

    if (action_mask & (1u << SOLACTION_JUMP))
        cmd->wants_jump = true;
}