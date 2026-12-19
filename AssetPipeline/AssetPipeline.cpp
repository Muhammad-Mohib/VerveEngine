#include "Logger.h"
#include "Result.h"
#include "GLTFImporter.h"
#include "AssetCooker.h"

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
	cont.SourcePath = "ImporterTestingModel.gltf";
	auto result = gltfImporter.Import(cont);
	auto data = result.Value();

	AssetPipeline::AssetCooker::Cook();
	//Testing Code
	//std::cout << "float vertices[] = {";
	//for (auto i = 0;i < data.Meshes.size(); ++i)
	//{
	//	for (auto j = 0; j < data.Meshes[i].Positions.size(); ++j)
	//	{
	//		glm::vec3 position = data.Meshes[i].Positions[j];

	//		std::cout << position.x << ", " << position.y << ", " << position.z << ", \n";
	//	}
	//}
	//std::cout << "};";

	//std::cout << "\n\n";

	//std::cout << "int indices[] = {";
	//for (auto i = 0;i < data.Meshes.size(); ++i)
	//{
	//	for (auto j = 0; j < data.Meshes[i].Indices.size(); ++j)
	//	{
	//		auto indice = data.Meshes[i].Indices[j];

	//		std::cout << indice << ",\n";
	//	}
	//}
	//std::cout << "};";

	return 0;
}