#pragma once
#include "AssetCooker.h"
#include <filesystem>
#include "CookedSkeleton.h"

namespace AssetPipeline
{
	class AssetWriter
	{
	public:
		static void WriteMesh(CookedMesh Mesh, const std::filesystem::path& Directory, const std::filesystem::path& Filename);
		static void WriteSkeleton(const CookedSkeleton& skeleton, const std::filesystem::path& directory, const std::string& fileName);
		static void WriteRig(const std::filesystem::path& path, const RigData& rig);
	};
}