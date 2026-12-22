#pragma once
#include <filesystem>
#include "../Shared/MeshData.h"
#include "../Shared/MeshHeader.h"
#include "../Shared/SkeletonHeader.h"
#include "../Shared/RigFormat.h"

struct MeshBin
{
	MeshHeader meshHeader;
	MeshData meshData;
};

struct SkeletonBin
{
	SkeletonHeader header;
	std::vector<JointData> joints;
};

class AssetReader
{
public:
	SkeletonBin ReadSkelBin(const std::filesystem::path& path);
	MeshBin ReadMeshBin(const std::filesystem::path& path);
	RigData ReadRigBin(const std::filesystem::path& path);
};