#pragma once
#include <vector>
#include <glm/glm.hpp>


struct MeshIR
{
	std::vector<glm::vec3> Positions;
	std::vector<glm::vec3> Normals;
	std::vector<glm::vec4> Tangents;

	std::vector<glm::vec2> UVs;
	std::vector<glm::vec4> Colors;

	std::vector<uint32_t> Indices;

	std::vector<glm::uvec4> Joints;
	std::vector<glm::vec4>  Weights;
	//std::vector<SkinInfluence> SkinWeights;
	//std::vector<SubmeshIR> Submeshes;
	//BoundingBox Bounds;
};