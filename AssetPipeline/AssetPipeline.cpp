#include "Logger.h"
using namespace AssetPipeline;

int main()
{
	AssetPipeline::Logger::Info("Hello world");
	AssetPipeline::Logger::Warning("Video memory budget is exceeded, please increase it in config.");
	AssetPipeline::Logger::Error("Asset serialization failed");
	return 0;
}