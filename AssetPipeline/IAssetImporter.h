#pragma once
#include <string>
#include "Result.h"
#include "ImportContext.h"

class IAssetImporter
{
public:
	virtual ~IAssetImporter() = default;

	virtual bool CanImport(const std::string& extension) const = 0;

	virtual AssetPipeline::Result<int> Import(const AssetPipeline::ImportContext& context) = 0;
};