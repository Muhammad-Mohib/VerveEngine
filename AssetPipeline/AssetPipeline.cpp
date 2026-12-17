#include "Logger.h"
#include "Result.h"
#include "GLTFImporter.h"

using namespace AssetPipeline;

AssetPipeline::Result<int> Test()
{
	return AssetPipeline::Error{ "Code broke errored!" };
}

int main()
{
	auto gltfImporter = GLTFImporter();

	auto cont = ImportContext();
	cont.SourceDirectory = "C:\\Users\\mohib\\source\\repos\\VerveEngine\\AssetPipeline";
	cont.SourcePath = "Cube.gltf";
	gltfImporter.Import(cont);

	return 0;
}