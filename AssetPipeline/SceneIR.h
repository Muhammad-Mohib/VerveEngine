#pragma once
#include <vector>
#include "MeshIR.h"
#include "NodeIR.h"

struct SceneIR
{
	std::vector<NodeIR> Nodes;
	std::vector<MeshIR> Meshes;
	//Skeletons
	//Animations
	//Materials
	//Textures
};