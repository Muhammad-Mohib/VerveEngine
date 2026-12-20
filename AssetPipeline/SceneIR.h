#pragma once
#include <vector>
#include "MeshIR.h"
#include "NodeIR.h"
#include "SkeletonIR.h"

struct SceneIR
{
	std::vector<NodeIR> Nodes;
	std::vector<MeshIR> Meshes;
	std::vector<glm::uvec4> Joints; // 4 bone numbers per vertex
	std::vector<glm::vec4> Weights; // how strongly each one pulls
	SkeletonIR Skeleton;
	//Skeletons
	//Animations
	//Materials
	//Textures
};