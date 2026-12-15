#pragma once
#include <string>

namespace AssetPipeline
{
	struct Config
	{
		std::string outputDirectory = "Build/Assets";

		bool generateNormals = true;
		bool generateTengents = true;
		bool generateLODs = false;

		uint32_t maxBoneInfluences = 4;
	};
}