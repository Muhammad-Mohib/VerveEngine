#pragma once
#include "glm/glm.hpp"
#include <glm/gtc/quaternion.hpp>
#include <string>
#include <vector>

struct JointIR
{
	std::string Name;
	int32_t Parent = -1; // index in joins, -1 is root

	//Bind pose relative to the parent joint
	glm::vec3 Translation = glm::vec3(0.0f);
	glm::quat Rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f); // w, x, y, z
	glm::vec3 Scale = glm::vec3(1.0f);

	glm::mat4 InverseBind = glm::mat4(1.0f);
	glm::mat4 ParentWorld = glm::mat4(1.0f);  // roots only: the nodes above it that aren't joint
};

struct SkeletonIR
{
	std::vector<JointIR> Joints;
};
