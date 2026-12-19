#pragma once
#include <cstdint>

struct Header
{
	char Magic[2];
	uint8_t Version;
	uint32_t VerticesCount;
	uint32_t IndicesCount;
	uint8_t IndexSize;
	uint8_t VertexSize;
	uint8_t Offset; //of each block in memory
};

