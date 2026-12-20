#include "GLTFImporter.h"
#include "cgltf.h"
#include "Logger.h"
#include "MeshIR.h"
#include <glm/gtc/type_ptr.hpp>
#include "SkeletonIR.h"

bool GLTFImporter::CanImport(const std::string& extension) const
{
	return false;
}

static SkeletonIR ReadSkeleton(const cgltf_skin& skin)
{
	SkeletonIR skeleton;

	std::unordered_map<const cgltf_node*, int32_t> indexOf;
	for (cgltf_size j = 0; j < skin.joints_count; ++j)
	{
		indexOf[skin.joints[j]] = static_cast<int32_t>(j);
	}

	for (cgltf_size j = 0;j < skin.joints_count;++j)
	{
		const cgltf_node* node = skin.joints[j];
		JointIR joint;

		joint.Name = node->name ? node->name : "";

		const auto parent = node->parent ? indexOf.find(node->parent) : indexOf.end();
		joint.Parent = parent != indexOf.end() ? parent->second : -1;

		if (node->has_translation) joint.Translation = glm::make_vec3(node->translation);
		if (node->has_rotation) joint.Rotation = glm::quat(node->rotation[3], node->rotation[0], node->rotation[1], node->rotation[2]);
		if (node->has_scale) joint.Scale = glm::make_vec3(node->scale);
		if (node->has_matrix) AssetPipeline::Logger::Info("WARNING: joint "+ joint.Name + " uses a matrix, not TRS");

		if (joint.Parent == -1 && node->parent)
		{
			float m[16];
			cgltf_node_transform_world(node->parent, m);
			joint.ParentWorld = glm::make_mat4(m);
		}

		if (skin.inverse_bind_matrices)
		{
			float m[16];
			cgltf_accessor_read_float(skin.inverse_bind_matrices, j, m, 16);
			joint.InverseBind = glm::make_mat4(m);
		}

		skeleton.Joints.push_back(joint);
	}

	return skeleton;
}

// Bind-pose model matrix of one joint, built only from the IR
static glm::mat4 ModelBind(const SkeletonIR& skeleton, int32_t j)
{
	glm::mat4 model(1.0f);

	for (; j != -1; j = skeleton.Joints[j].Parent)
	{
		const JointIR& joint = skeleton.Joints[j];
		const glm::mat4 local = glm::translate(glm::mat4(1.0f), joint.Translation)
			* glm::mat4_cast(joint.Rotation)
			* glm::scale(glm::mat4(1.0f), joint.Scale);
		model = local * model;

		if (joint.Parent == -1)
			model = joint.ParentWorld * model;
	}

	return model;
}


static float MaxDiff(const glm::mat4& a, const glm::mat4& b)
{
	float d = 0.0f;
	for (int c = 0; c < 4; ++c)
		for (int r = 0; r < 4; ++r)
			d = std::max(d, std::abs(a[c][r] - b[c][r]));
	return d;
}

static void LogSkeleton(const SkeletonIR& skeleton, const cgltf_skin& skin)
{
	AssetPipeline::Logger::Info("Joints: " + std::to_string(skeleton.Joints.size()));

	float hierarchyError = 0.0f, bindError = 0.0f;

	for (size_t j = 0; j < skeleton.Joints.size(); ++j)
	{
		const JointIR& joint = skeleton.Joints[j];
		const std::string parent = joint.Parent == -1 ? "(root)" : skeleton.Joints[joint.Parent].Name;
		AssetPipeline::Logger::Info("  " + std::to_string(j) + " " + joint.Name + " <- " + parent);

		const glm::mat4 model = ModelBind(skeleton, static_cast<int32_t>(j));

		float m[16];
		cgltf_node_transform_world(skin.joints[j], m);
		hierarchyError = std::max(hierarchyError, MaxDiff(model, glm::make_mat4(m)));
		bindError = std::max(bindError, MaxDiff(model * joint.InverseBind, glm::mat4(1.0f)));
	}

	AssetPipeline::Logger::Info("Hierarchy error: " + std::to_string(hierarchyError));
	AssetPipeline::Logger::Info("Bind error: " + std::to_string(bindError));
}

static void LogSkin(const MeshIR& mesh, size_t jointCount)
{
	if (mesh.Joints.empty())
	{
		AssetPipeline::Logger::Info("Skin: none (" + std::to_string(mesh.Positions.size()) + " positions)");
		return;
	}

	if (mesh.Weights.size() != mesh.Joints.size())
	{
		AssetPipeline::Logger::Info("Skin ERROR: " + std::to_string(mesh.Joints.size()) + " joints but "
			+ std::to_string(mesh.Weights.size()) + " weights");
		return;
	}

	uint32_t maxJoint = 0;
	float minSum = 1e9f, maxSum = 0.0f;
	size_t zero = 0;

	for (size_t v = 0; v < mesh.Joints.size(); ++v)
	{
		for (int k = 0; k < 4; ++k)
			if (mesh.Weights[v][k] > 0.0f)
				maxJoint = std::max(maxJoint, mesh.Joints[v][k]);

		const float sum = mesh.Weights[v].x + mesh.Weights[v].y + mesh.Weights[v].z + mesh.Weights[v].w;
		minSum = std::min(minSum, sum);
		maxSum = std::max(maxSum, sum);
		if (sum == 0.0f) ++zero;
	}

	AssetPipeline::Logger::Info("Skin: " + std::to_string(mesh.Positions.size()) + " positions, "
		+ std::to_string(mesh.Joints.size()) + " joints, " + std::to_string(mesh.Weights.size()) + " weights");
	AssetPipeline::Logger::Info("  Highest joint used: " + std::to_string(maxJoint) + " (must be below " + std::to_string(jointCount) + ")");
	AssetPipeline::Logger::Info("  Weight sums: " + std::to_string(minSum) + " to " + std::to_string(maxSum) + ", zero: " + std::to_string(zero));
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

	if (rawData->skins_count > 0)
	{
		scene.Skeleton = ReadSkeleton(rawData->skins[0]);
		LogSkeleton(scene.Skeleton, rawData->skins[0]);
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
				else if (attribute.type == cgltf_attribute_type_joints && attribute.index == 0)
				{
					const cgltf_accessor* acc = attribute.data;

					for (cgltf_size v = 0;v < acc->count;++v)
					{
						cgltf_uint value[4]{};
						cgltf_accessor_read_uint(acc, v, value, 4);
						meshIR.Joints.emplace_back(value[0], value[1], value[2], value[3]);
					}
				}
				else if (attribute.type == cgltf_attribute_type_weights && attribute.index == 0)
				{
					const cgltf_accessor* acc = attribute.data;

					for (cgltf_size v = 0;v < acc->count;++v)
					{
						float value[4]{};
						cgltf_accessor_read_float(acc, v, value, 4);
						meshIR.Weights.emplace_back(value[0], value[1], value[2], value[3]);
					}
				}
				else
				{
					continue;
				}
			}
			if (prim.indices)
			{
				for (auto i = 0;i+2 < prim.indices->count;i+=3)
				{
					meshIR.Indices.emplace_back(cgltf_accessor_read_index(prim.indices, i));
					meshIR.Indices.emplace_back(cgltf_accessor_read_index(prim.indices, i+1));
					meshIR.Indices.emplace_back(cgltf_accessor_read_index(prim.indices, i+2));
				}
			}
		
		}
		LogSkin(meshIR, scene.Skeleton.Joints.size());
		scene.Meshes.push_back(std::move(meshIR));
	}
	return scene;
}
