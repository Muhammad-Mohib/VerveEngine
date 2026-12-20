#include "Logger.h"
#include "Result.h"
#include "GLTFImporter.h"
#include "AssetCooker.h"
#include "AssetWriter.h"

using namespace AssetPipeline;


int main()
{
	auto gltfImporter = GLTFImporter();
	auto ctx = ImportContext();
	ctx.SourceDirectory = "C:\\Users\\mohib\\source\\repos\\VerveEngine\\AssetPipeline";
	ctx.SourcePath = "monkey_test.gltf";
	auto result = gltfImporter.Import(ctx);
	auto data = result.Value();
	
	auto MeshCooked = AssetPipeline::AssetCooker::CookMesh(data.Meshes);
	AssetPipeline::AssetWriter::WriteMesh(MeshCooked.Value(), ctx.SourceDirectory, "VERVE_TEST2.meshbin");

	return 0;
}