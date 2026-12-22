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
	ctx.SourcePath = "fred.gltf";
	auto result = gltfImporter.Import(ctx);
	auto data = result.Value();
	
	auto MeshCooked = AssetPipeline::AssetCooker::CookMesh(data.Meshes, data.Skeleton.Joints.size());

	if (MeshCooked.IsError())
	{
		AssetPipeline::Logger::Info(MeshCooked.GetError().Message);
		return 1;
	}

	AssetPipeline::AssetWriter::WriteMesh(MeshCooked.Value(), ctx.SourceDirectory, "VERVE_TEST2.meshbin");

	if (data.Skeleton.Joints.empty())
		return 1;

	auto skeletonCooked = AssetPipeline::AssetCooker::CookSkeleton(data.Skeleton);
	if (skeletonCooked.IsError())
		AssetPipeline::Logger::Info(skeletonCooked.GetError().Message);
	else
		AssetPipeline::AssetWriter::WriteSkeleton(skeletonCooked.Value(), ctx.SourceDirectory, "VERVE_TEST2.skelbin");

	RigDefinition rigDef;

	const std::filesystem::path rigFile = std::filesystem::path(ctx.SourcePath).replace_extension(".rig.json");
	if (std::filesystem::exists(rigFile))
	{
		auto loaded = LoadRigDefinition(rigFile);
		rigDef = loaded.Value();
	}

	auto rig = AssetCooker::CookRig(data.Skeleton, rigDef);
	AssetWriter::WriteRig("C:\\Users\\mohib\\source\\repos\\VerveEngine\\AssetPipeline\\VERVE_TEST2.rigbin", rig.Value());

	return 0;
}