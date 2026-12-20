#include "GLTFImporter.h"
#include "cgltf.h"
#include "Logger.h"
#include "MeshIR.h"
#include <glm/gtc/type_ptr.hpp>

bool GLTFImporter::CanImport(const std::string& extension) const
{
	return false;
}

AssetPipeline::Result<SceneIR> GLTFImporter::Import(const AssetPipeline::ImportContext& context)
{
	cgltf_options opt = {};

	cgltf_data* rawData = nullptr;

	auto path = context.SourceDirectory / context.SourcePath;

	SceneIR scene = SceneIR();

	const cgltf_result parseResult = cgltf_parse_file(&opt, path.string().c_str(), &rawData);

	if (parseResult != cgltf_result_success)
	{
		return AssetPipeline::Error("glTF parse failed, cgltf code: " + std::to_string(parseResult));
	}

	std::unique_ptr<cgltf_data, decltype(&cgltf_free)> data(
		rawData, &cgltf_free
	);

	auto filename = context.SourcePath.string();

	const cgltf_result bufferResult = cgltf_load_buffers(&opt, rawData, filename.c_str());

	if (bufferResult != cgltf_result_success)
	{
		return AssetPipeline::Error("glTF buffer result failed, cgltf code: " + std::to_string(bufferResult));
	}


	for (auto i = 0; i < rawData->nodes_count;++i)
	{
		//auto mesh = rawData->meshes[i];
		const cgltf_node& node = rawData->nodes[i];
		if (!node.mesh)
			continue;

		auto meshIR = MeshIR(); // Exceptions aren't handled right now. If it grows larger than the ram limit it would not be handled
		
		float m[16];
		cgltf_node_transform_world(&node, m);
		const glm::mat4 world = node.skin ? glm::mat4(1.0f) : glm::make_mat4(m);
		const glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(world)));

		for (cgltf_size primitive = 0;primitive < node.mesh->primitives_count; ++primitive )
		{
			//AssetPipeline::Logger::Info("----------------------------");
			//AssetPipeline::Logger::Info("Vertices");
			const cgltf_primitive& prim = node.mesh->primitives[primitive];

			for (auto attr = 0; attr < prim.attributes_count; ++attr)
			{
				const cgltf_attribute& attribute = prim.attributes[attr];
				
				if (attribute.type == cgltf_attribute_type_position)
				{
					const cgltf_accessor* acc = attribute.data;

					for (auto attrData = 0;attrData < acc->count; ++attrData)
					{
						float value[3]{};
						cgltf_accessor_read_float(acc, attrData, value, 3);
						meshIR.Positions.emplace_back(world * glm::vec4(value[0], value[1], value[2], 1.0f));
					}
				}
				else if (attribute.type == cgltf_attribute_type_texcoord && attribute.index == 0)
				{
					const cgltf_accessor* acc = attribute.data;

					for (auto a=0;a<acc->count;++a)
					{
						float value[2]{};
						cgltf_accessor_read_float(acc, a, value, 2);
						meshIR.UVs.emplace_back(glm::vec2(value[0], value[1]));
					}
					//AssetPipeline::Logger::Info("----------------------------");
				}
				else if (attribute.type == cgltf_attribute_type_normal)
				{
					const cgltf_accessor* acc = attribute.data;
					for (auto n = 0;n < acc->count;++n)
					{
						float value[3]{};
						cgltf_accessor_read_float(acc, n, value, 3);
						meshIR.Normals.emplace_back(glm::normalize(normalMatrix * glm::vec3(value[0], value[1], value[2])));
					}
				}
				else
				{
					continue;
				}
			}
			
			AssetPipeline::Logger::Info("----------------------------");
			AssetPipeline::Logger::Info("Indices");

			if (prim.indices)
			{
				for (auto i = 0;i+2 < prim.indices->count;i+=3)
				{
					//AssetPipeline::Logger::Info(
					//	std::to_string(cgltf_accessor_read_index(prim.indices, i)) + " " +
					//	std::to_string(cgltf_accessor_read_index(prim.indices, i + 1)) + " " +
					//	std::to_string(cgltf_accessor_read_index(prim.indices, i + 2)));
					meshIR.Indices.emplace_back(cgltf_accessor_read_index(prim.indices, i));
					meshIR.Indices.emplace_back(cgltf_accessor_read_index(prim.indices, i+1));
					meshIR.Indices.emplace_back(cgltf_accessor_read_index(prim.indices, i+2));
				}
			}
		
		}

		scene.Meshes.push_back(std::move(meshIR));
	}
	return scene;
}
