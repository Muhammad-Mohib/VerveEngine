#pragma once
#include "Result.h"
#include "MeshIR.h"
#include "../Shared/MeshData.h"
#include "../Shared/MeshHeader.h"

namespace AssetPipeline
{
	struct CookedMesh {
		MeshHeader meshHeader;
		MeshData meshData;
	};

	class AssetCooker
	{
	public:
		static Result<CookedMesh> CookMesh(const std::vector<MeshIR>& Mesh);
	};
}