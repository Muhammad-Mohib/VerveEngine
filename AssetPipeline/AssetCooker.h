#pragma once
#include "Result.h"
#include "MeshIR.h"
#include "MeshData.h"
#include "MeshHeader.h"

namespace AssetPipeline
{
	struct CookedMesh {
		MeshHeader meshHeader;
		MeshData meshData;
	};

	class AssetCooker
	{
	public:
		static Result<CookedMesh> CookMesh(MeshIR& Mesh);
	};
}