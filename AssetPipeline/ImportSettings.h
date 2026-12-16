#pragma once
#include <cstdint>

namespace AssetPipeline
{
	struct ImportSettings
	{
		bool importMeshes = true;
		bool importMaterials = true;
		bool importTextures = true;
		bool importAnimations = false;
		bool importSkeletons = false;

		bool flipUVs = false;
		bool flipUVs = false;

		float ScaleFactor = 1.0f;
		uint32_t maxBoneInfluences = 4;
	};
}