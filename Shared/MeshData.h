#pragma once
#include <vector>
#include "Vertex.h"
#include "SubMesh.h"
struct MeshData
{
	std::vector<SubMesh>  SubMeshes;
	std::vector<Vertex> Vertices;
	std::vector<uint16_t> Indices;
};