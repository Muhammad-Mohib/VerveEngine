#pragma once
#include <string>
#include "Result.h"
#include "ImportContext.h"
#include "SceneIR.h"

class IAssetImporter
{
public:
	virtual ~IAssetImporter() = default;

	virtual bool CanImport(const std::string& extension) const = 0;

	virtual AssetPipeline::Result<SceneIR> Import(const AssetPipeline::ImportContext& context) = 0;
};