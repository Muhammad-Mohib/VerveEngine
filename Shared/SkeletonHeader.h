#pragma once
#include<cstdint>


struct JointData
{
    int32_t Parent; // -1 = root, otherwise always lower than this joint's index
    float   Translation[3];  // bind pose, relative to the parent
    float   Rotation[4];     // x, y, z, w
    float   Scale[3];
    float   InverseBind[16]; // column-major
};

struct SkeletonHeader
{
    char Magic[4];
    uint8_t Version;
    uint8_t JointSize;
    uint16_t JointCount;
    float RootTransform[16];
};


static_assert(sizeof(SkeletonHeader) == 72);
static_assert(sizeof(JointData) == 108);