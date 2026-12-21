#pragma once
#include <GLM/ext/vector_float3.hpp>
#include <GLM/ext/quaternion_float.hpp>
#include "AssetReader.h"
#include <GLM/gtc/type_ptr.hpp>

struct JointPose
{
	glm::vec3 Translation;
	glm::quat Rotation;
	glm::vec3 Scale;
};


class Pose
{
public:
	static std::vector<JointPose> BindPose(const SkeletonBin& skeleton);
	static std::vector<glm::mat4> ComputeSkinMatrices(const SkeletonBin& skeleton, std::vector<JointPose>& pose);
};

