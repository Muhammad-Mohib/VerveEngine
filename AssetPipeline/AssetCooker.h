#pragma once
#include "Result.h"
#include "MeshIR.h"
#include "../Shared/MeshData.h"
#include "../Shared/MeshHeader.h"
#include "../Shared/SkeletonHeader.h"
#include "../Shared/SkinnedVertex.h"
#include "SkeletonIR.h"

namespace AssetPipeline
{
	struct CookedMesh {
		MeshHeader meshHeader;
		MeshData meshData;
	};

	struct CookedSkeleton
	{
		SkeletonHeader header;
		std::vector<JointData> joints;
	};

	class AssetCooker
	{
	public:
		static Result<CookedSkeleton> CookSkeleton(const SkeletonIR& skeleton);
		static Result<CookedMesh> CookMesh(const std::vector<MeshIR>& Mesh, size_t jointCount);
	};
}