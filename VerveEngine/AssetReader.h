#pragma once
#include <filesystem>
#include "../Shared/MeshData.h"
#include "../Shared/MeshHeader.h"

struct MeshBin
{
	MeshHeader meshHeader;
	MeshData meshData;
};

class AssetReader
{
public:
	MeshBin ReadMeshBin(const std::filesystem::path& path);
};