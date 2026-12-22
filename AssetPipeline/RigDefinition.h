#pragma once
#include "../Shared/RigFormat.h"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <string>
#include <vector>
#include "Result.h"
#include<filesystem>

struct ChainDef
{
	std::string Name;
	std::string From;
	std::string To;
	bool HasPole = false;
	glm::vec3 Pole = glm::vec3(0.0f);
	bool HasAim = false;
	glm::vec3 Aim = glm::vec3(0.0f);
	bool KeepTipRotation = false;
};

struct ControlDef
{
	std::string Name;
	std::string Bone;
	ControlType Type = ControlType::Rotate;
	glm::vec3 Axis = glm::vec3(0.0f, 1.0f, 0.0f);
};

struct RigDefinition
{
	glm::vec3 Forward = glm::vec3(0.0f,0.0f, 1.0f);
	std::vector<ChainDef> Chains;
	std::vector<ControlDef> Controls;

	std::vector<glm::vec3> ReferenceTranslation;
	std::vector<glm::quat> ReferenceRotation;
};

AssetPipeline::Result<RigDefinition> LoadRigDefinition(const std::filesystem::path& path);