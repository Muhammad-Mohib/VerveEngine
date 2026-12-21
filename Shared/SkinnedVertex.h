#pragma once
#include<cstdint>


struct SkinnedVertex
{
    Vertex Base;
    uint8_t Joints[4];
    float Weights[4];
};

static_assert(sizeof(SkinnedVertex) == 52);