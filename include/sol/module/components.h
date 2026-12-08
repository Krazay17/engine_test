#pragma once
#include "sol/types.h"
#include "sol/math.h"

typedef struct
{
    Vec3 pos, pos_last, pos_draw;
} ScXform;

typedef struct
{
    Vec3 dims;
    Vec3 vel;
    float grav;
    float accel;
    float speed;
} ScBody;


#define COMPONENT_LIST(X) \
    X(ScXform)            \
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