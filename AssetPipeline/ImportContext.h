#pragma once
#include <filesystem>
#include "ImportSettings.h"

namespace AssetPipeline
{
	struct ImportContext
	{
		//Source File being imported
		std::filesystem::path SourcePath;

		//Directory containing the source file
		std::filesystem::path SourceDirectory;

		ImportSettings Settings;
	};
}