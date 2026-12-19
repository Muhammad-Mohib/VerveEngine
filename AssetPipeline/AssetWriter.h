#pragma once
#include "AssetCooker.h"
#include <filesystem>

namespace AssetPipeline
{
	class AssetWriter
	{
	public:
		static void WriteMesh(CookedMesh Mesh, const std::filesystem::path& Directory, const std::filesystem::path& Filename);
	};
}