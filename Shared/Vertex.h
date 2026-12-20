#pragma once
#include <cstdint>

class Normal
{
public:
	float nx,ny,nz;
};

class UV
{
public:
	float x;
	float y;
};

class Vertex
{
public:
	float Position[3];
	Normal Normals;
	UV UVs;
};

static_assert(sizeof(Vertex) == 32);