#pragma once
#include "sol/math.h"
#include "sol/types.h"

typedef struct
{
    vec3 pos, pos_last, pos_draw;
} ScXform;

typedef struct
{
    enum
    {
        BODY_RECT,
        BODY_3D,
    } kind;
    vec3  dims;
    vec3  vel;
    float grav;
    float accel;
    float speed;
} ScBody;

typedef struct
{
    enum
    {
        PRINT_POS,
    } Print;
} ScDebug;

typedef struct
{
    enum
    {
        VIEW_RECT,
    } kind;
    vec3 dims;
    vec4 color;
} ScView;

typedef struct
{
    enum
    {
        CMD_LOCALPLAYER,
    } kind;
    vec3 wishdir;
    bool wants_jump;
} ScCmd;

#define COMPONENT_LIST(X)                                                                                              \
    X(ScXform)                                                                                                         \
    X(ScCmd)                                                                                                           \
    X(ScDebug)                                                                                                         \
    X(ScView)                                                                                                          \
    X(ScBody)

typedef enum
{
#define COMPONENT_ENUM(T) HAS_##T,
    COMPONENT_LIST(COMPONENT_ENUM)
#undef COMPONENT_ENUM
    COMPONENT_COUNT,
} ComponentKind;

#define ADD_COMPONENT(T) T *Add_##T(World *world, int id);
COMPONENT_LIST(ADD_COMPONENT)
#undef ADD_COMPONENT

#define UPDATE_COMPONENT(T) void Update_##T(World *world, double dt);
COMPONENT_LIST(UPDATE_COMPONENT)
#undef UPDATE_COMPONENT

void Cmd_SetAction(ScCmd *cmd, u32 action_mask, float yaw);