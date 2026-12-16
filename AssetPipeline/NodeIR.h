#include <string>
#include<GLM/glm.hpp>

struct NodeIR
{
	std::string Name;
	int32_t ParentIndex;
	glm::vec3 Translation;
	glm::vec3 Rotation;
	glm::vec3 Scale;
	int32_t SkeletonIndex;
};