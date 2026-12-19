#pragma once
#include <cstdint>

class Normal
{
public:
	float Value;
};

class UV
{
public:
	float x;
	float y;
	float z;
};

class Vertex
{
public:
	float Position[3];
	//Normal Normals[3];
	//UV UVs;
};