#pragma once
#include "IAssetImporter.h"

class GLTFImporter : public IAssetImporter
{
public:
	bool CanImport(const std::string& extension) const override;
	AssetPipeline::Result<int> Import(const AssetPipeline::ImportContext& context) override;
};