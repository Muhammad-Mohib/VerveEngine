#pragma once
#include <cstdint>
struct MeshHeader
{
	char Magic[4];
	uint8_t Version;
	uint8_t IndexSize;
	uint8_t VertexSize;
	uint32_t VerticesCount;
	uint32_t IndicesCount;
	uint32_t SubMeshCount;
};