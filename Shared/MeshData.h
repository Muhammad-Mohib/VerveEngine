#pragma once
#include <vector>
#include "Vertex.h"
#include "SubMesh.h"
#include "SkinnedVertex.h"

struct MeshData
{
	std::vector<SubMesh>  SubMeshes;
	std::vector<Vertex> Vertices;
	std::vector<uint16_t> Indices;
	std::vector<SkinnedVertex> SkinnedVertices; // used only when model has bones instead of vertices
};