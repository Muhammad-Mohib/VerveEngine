#pragma once
#include "IAssetImporter.h"
#include "SceneIR.h"

class GLTFImporter : public IAssetImporter
{
public:
	bool CanImport(const std::string& extension) const override;
	AssetPipeline::Result<SceneIR> Import(const AssetPipeline::ImportContext& context) override;
};