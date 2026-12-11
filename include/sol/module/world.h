/*
 * File: world.h
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-07
 *
 */
#pragma once
#include "sol/module/components.h"
#include "sol/types.h"

#define MAX_ENTS 256
#define MAX_SYSTEMS 32

typedef void (*SystemUpdate)(World *, double);
typedef struct System
{
    SystemUpdate update[MAX_SYSTEMS];
    int          count;
} System;

typedef enum
{
    SYSTEMPHASE_PRE,
    SYSTEMPHASE_STEP,
    SYSTEMPHASE_POST,
    SYSTEMPHASE_COUNT,
} SystemPhase;

struct World
{
    int    tickCount;
    System systems[SYSTEMPHASE_COUNT];
    u32    system_reg[SYSTEMPHASE_COUNT];

    bool  ents_active[MAX_ENTS];
    void *components[COMPONENT_COUNT];
};

#define SYSTEM_LIST(X)                                                                                                 \
    X(XformLast, SYSTEMPHASE_STEP)                                                                                     \
    X(Cmd, SYSTEMPHASE_STEP)                                                                                           \
    X(Body, SYSTEMPHASE_STEP)                                                                                          \
    X(View, SYSTEMPHASE_POST)                                                                                          \
    X(Debug, SYSTEMPHASE_POST)

typedef enum
{
#define SYSTEM_FLAG(T, ...) SYSTEMKIND_##T,
    SYSTEM_LIST(SYSTEM_FLAG)
#undef SYSTEM_FLAG
    SYSTEMKIND_COUNT,
} SystemKind;

#define SYSTEM_UPDATE(T, ...) void Update_##T(World *world, double);
SYSTEM_LIST(SYSTEM_UPDATE)
#undef SYSTEM_UPDATE

int  World_Init(World *world);
void World_Deinit(World *world);
void World_Sys_Add(World *world, SystemKind kind, SystemPhase phase);
void World_Sys_AddAll(World *world);
void World_Update(World *world, SystemPhase phase, double dt);
void World_Render(World *world, Gfx *gfx, float alpha);

static inline int World_Create_Ent(World *world)
{
    int id = 0;
    while (world->ents_active[id] != false)
        id++;
    world->ents_active[id] = true;
    return id;
}
typedef struct SparseSet
{
    int    cnt, cap;
    int   *sparse, *dense;
    void  *data;
    size_t data_size;
} SparseSet;

#define SPARSE_SETS(T)                                                                                                 \
    typedef struct SparseSet_##T                                                                                       \
    {                                                                                                                  \
        int    cnt, cap;                                                                                               \
        int   *sparse, *dense;                                                                                         \
        T     *data;                                                                                                   \
        size_t data_size;                                                                                              \
    } SparseSet_##T;
COMPONENT_LIST(SPARSE_SETS)
#undef SPARSE_SETS

#define Add_Component(WORLD, ID, T, C)                                                                                 \
    SparseSet_##T *set = WORLD->components[HAS_##T];                                                                   \
    if (!set)                                                                                                          \
    {                                                                                                                  \
        set                        = calloc(1, sizeof(*set));                                                          \
        WORLD->components[HAS_##T] = set;                                                                              \
    }                                                                                                                  \
    if (!set->sparse)                                                                                                  \
    {                                                                                                                  \
        set->sparse = malloc(sizeof(*set->sparse) * MAX_ENTS);                                                         \
        memset(set->sparse, -1, sizeof(*set->sparse) * MAX_ENTS);                                                      \
    }                                                                                                                  \
    if (set->sparse[ID] != -1)                                                                                         \
        return &set->data[set->sparse[ID]];                                                                            \
    if (!set->data)                                                                                                    \
    {                                                                                                                  \
        set->data = calloc(2, sizeof(T));                                                                              \
    }                                                                                                                  \
    if (set->cnt >= set->cap)                                                                                          \
    {                                                                                                                  \
        set->cap   = set->cap == 0 ? 1 : set->cap * 2;                                                                 \
        set->data  = realloc(set->data, set->cap * sizeof(T));                                                         \
        set->dense = realloc(set->dense, set->cap * sizeof(*set->dense));                                              \
    }                                                                                                                  \
    int idx         = set->cnt++;                                                                                      \
    set->dense[idx] = ID;                                                                                              \
    set->sparse[ID] = idx;                                                                                             \
    set->data_size  = sizeof(T);                                                                                       \
    T *C            = &set->data[idx];

void *World_Get_CompE(World *world, int id, u64 flag);
#define World_Get_Comp(W, ID, T) ((T *)World_Get_CompE((W), (ID), (HAS_##T)))

#define World_Get_Set(W, T) ((SparseSet_##T *)W->components[HAS_##T])
#define forc(W, ID, T, AS) for (T *AS = World_Get_Comp(W, ID, T); AS; AS = NULL)

#define forset(W, T, AS)                                                                                               \
    for (SparseSet_##T *set = World_Get_Set(W, T); set; set = NULL)                                                    \
        for (int i = set->cnt - 1; i >= 0; i--)                                                                        \
            for (T *AS = &set->data[i]; AS; AS = NULL)
