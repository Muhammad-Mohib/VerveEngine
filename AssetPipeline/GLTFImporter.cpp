#include "GLTFImporter.h"
#include "cgltf.h"
#include "Logger.h"
#include "MeshIR.h"

bool GLTFImporter::CanImport(const std::string& extension) const
{
	return false;
}

AssetPipeline::Result<int> GLTFImporter::Import(const AssetPipeline::ImportContext& context)
{
	cgltf_options opt = {};

	cgltf_data* rawData = nullptr;

	auto path = context.SourceDirectory / context.SourcePath;
	const cgltf_result parseResult = cgltf_parse_file(&opt, path.string().c_str(), &rawData);

	if (parseResult != cgltf_result_success)
	{
		return -1;
	}

	std::unique_ptr<cgltf_data, decltype(&cgltf_free)> data(
		rawData, &cgltf_free
	);

	const cgltf_result bufferResult = cgltf_load_buffers(&opt, rawData, "fred.gltf");

	if (bufferResult != cgltf_result_success)
	{
		return -1;
	}

	for (auto i = 0; i < rawData->meshes_count;++i)
	{
		auto mesh = rawData->meshes[i];


		for (auto primitive = 0;primitive < mesh.primitives_count; ++primitive )
		{

			const cgltf_primitive& prim = mesh.primitives[primitive];
			for (auto attr = 0; attr < prim.attributes_count; ++attr)
			{
				const cgltf_attribute& attribute = prim.attributes[attr];
				const cgltf_accessor* acc = attribute.data;
				const cgltf_size components = cgltf_num_components(acc->type);

				for (auto attrData = 0;attrData < mesh.primitives[primitive].attributes[attr].data->count; ++attrData)
				{
					float value[4]{};
					cgltf_accessor_read_float(acc, attrData, value, components);
					std::string line;
					for (cgltf_size c = 0; c < components; ++c)
						line += std::to_string(value[c]) + " ";

					AssetPipeline::Logger::Info(line);

				}
			}
			
			if (prim.indices)
			{
				for (auto i = 0;i+2 < prim.indices->count;i+=3)
				{
					AssetPipeline::Logger::Info(
						std::to_string(cgltf_accessor_read_index(prim.indices, i)) + " " +
						std::to_string(cgltf_accessor_read_index(prim.indices, i + 1)) + " " +
						std::to_string(cgltf_accessor_read_index(prim.indices, i + 2)));

				}
			}
		
		}

	}


	

	//for (cgltf_size i = 0; i < data->meshes_count; ++i)
	//{
	//	const cgltf_mesh& mesh = data->meshes[i];
	//	auto meshIR = MeshIR();
	//	
	//	for (cgltf_size j = 0;i < mesh.primitives_count; j++)
	//	{
	//		const auto primitive = mesh.primitives[j];

	//		for (cgltf_size k = 0; k < primitive.attributes_count; ++k)
	//		{
	//			const cgltf_attribute& attribute = primitive.attributes[k];

	//			if (attribute.type == cgltf_attribute_type_normal)
	//			{
	//				//const auto accessor = attribute.data;

	//				//for (cgltf_size v = 0; v < accessor->count; v++)
	//				//{
	//				//	float normal[3];
	//				//	cgltf_accessor_read_float(accessor, v, normal, 3);
	//				//	meshIR.Normals.emplace_back(normal[0]);
	//				//	meshIR.Normals.emplace_back(normal[1]);
	//				//	meshIR.Normals.emplace_back(normal[2]);
	//				//}
	//			}
	//		}
	//	}

	//	AssetPipeline::Logger::Info(mesh.name);
	//}
	return 1;
}
