#pragma once
#include <cstdint>

namespace AssetPipeline
{
	using AssetID = uint64_t;

	enum class AssetType : uint32_t
	{
		Mesh, 
		Skeleton,
		Animation,
		Material,
		Texture,
		Scene
	};

	struct AssetMetadata
	{
		AssetID id;
		AssetType type;
		uint32_t version;
	};

	AssetID GenerateAssetID();
}



//AssetID GenerateAssetID();
//
//void LogInfo(const char* message);
//
//void LogWarning(const char* message);
//
//void LogError(const char* message);
