#include "AssetCooker.h"
#include<fstream>
#include "Logger.h"
#include "CookedSkeleton.h"
#include <GLM/gtc/type_ptr.hpp>
#include "VertexHelper.h"
#include "../Shared/RigMath.h"
#include <unordered_set>

//struct VertexHash
//{
//	size_t operator()(const Vertex& v) const
//	{
//		return std::hash<std::string_view>{}({ reinterpret_cast<const char*>(&v), sizeof(Vertex) });
//	}
//};
//
//struct VertexEqual
//{
//	bool operator()(const Vertex& a, const Vertex& b) const
//	{
//		return std::memcmp(&a, &b, sizeof(Vertex)) == 0;
//	}
//};

namespace AssetPipeline
{
	Result<CookedSkeleton> AssetCooker::CookSkeleton(const SkeletonIR& skeleton)
	{
		if (skeleton.Joints.empty() || skeleton.Joints.size() > 256)
			return Error{ "Skeleton must have 1 to 256 joints" };

		CookedSkeleton cooked{};
		memcpy(cooked.header.Magic, "Skel", 4);
		cooked.header.Version = 1;
		cooked.header.JointSize = sizeof(JointData);
		cooked.header.JointCount = static_cast<uint16_t>(skeleton.Joints.size());

		const glm::mat4* rootTransform = nullptr;

		for (size_t j = 0; j < skeleton.Joints.size();++j)
		{
			const JointIR& joint = skeleton.Joints[j];

			if (joint.Parent >= static_cast<int32_t>(j))
				return Error{ "Joint " + joint.Name + " comes before its parent" };

			if (joint.Parent == -1)
			{
				if (rootTransform && *rootTransform != joint.ParentWorld)
					return Error{ "Root joints have different parent transforms" };
				rootTransform = &joint.ParentWorld;
			}

			JointData data{};
			data.Parent = joint.Parent;
			memcpy(data.Translation, glm::value_ptr(joint.Translation), sizeof(data.Translation));
			data.Rotation[0] = joint.Rotation.x;
			data.Rotation[1] = joint.Rotation.y;
			data.Rotation[2] = joint.Rotation.z;
			data.Rotation[3] = joint.Rotation.w;
			memcpy(data.Scale, glm::value_ptr(joint.Scale), sizeof(data.Scale));
			memcpy(data.InverseBind, glm::value_ptr(joint.InverseBind), sizeof(data.InverseBind));

			cooked.joints.push_back(data);

		}

		if (!rootTransform)
			return Error{ "Skeleton has no root joint" };
		memcpy(cooked.header.RootTransform, glm::value_ptr(*rootTransform), sizeof(cooked.header.RootTransform));
		return cooked;
	}
	Result<CookedMesh> AssetCooker::CookMesh(const std::vector<MeshIR>& Meshes, size_t jointCount)
	{

		MeshData meshData;
		const bool skinned = !Meshes.empty() && !Meshes[0].Joints.empty();

		for (auto& Mesh : Meshes)
		{
			if (Mesh.Joints.empty() == skinned)
			{
				return Error("A model can't mix skinned and static meshes yet");
			}

			if (skinned && (Mesh.Joints.size() != Mesh.Positions.size() || Mesh.Weights.size() != Mesh.Positions.size()))
			{
				return Error("Joints and weights must match the number of positions");
			}

			SubMesh part{};
			part.FirstIndex = static_cast<uint32_t>(meshData.Indices.size());
			part.IndexCount = static_cast<uint32_t>(Mesh.Indices.size());
			part.BaseVertex = static_cast<uint32_t>(skinned ? meshData.SkinnedVertices.size() : meshData.Vertices.size());
			meshData.SubMeshes.push_back(part);

			//std::unordered_map<Vertex, uint32_t, VertexHash, VertexEqual> seen;
			//std::vector<uint32_t> remap(Mesh.Positions.size());

			size_t unique = 0;

			if (skinned)
			{
				std::vector<SkinnedVertex> raw(Mesh.Positions.size());

				for (size_t i = 0;i < Mesh.Positions.size();++i)
				{
					raw[i].Base = MakeVertex(Mesh, i);
					if (!SetSkin(raw[i], Mesh.Joints[i], Mesh.Weights[i], jointCount))
						return Error{ "A vertex uses a joint that doesn't exist" };
				}

				unique = AppendMerged(raw, Mesh.Indices, meshData.SkinnedVertices, meshData.Indices);
			}
			else
			{
				std::vector<Vertex> raw(Mesh.Positions.size());
				for (size_t i = 0; i < raw.size(); ++i)
					raw[i] = MakeVertex(Mesh, i);
				unique = AppendMerged(raw, Mesh.Indices, meshData.Vertices, meshData.Indices);
			}

			AssetPipeline::Logger::Info("Vertices: " + std::to_string(Mesh.Positions.size()) + " -> " + std::to_string(unique));

			if (unique > 65535)
				return Error{ "A part has too many vertices for 16-bit indices" };

			//for (size_t i=0;i<Mesh.Positions.size();++i)
			//{
			//	const glm::vec3& position = Mesh.Positions[i];
			//	const glm::vec3& normal = i < Mesh.Normals.size() ? Mesh.Normals[i] : glm::vec3(0.0f, 1.0f, 0.0f);
			//	const glm::vec2& uv = i < Mesh.UVs.size() ? Mesh.UVs[i] : glm::vec2(0.0f);

			//	Vertex V;
			//	V.Position[0] = position.x;
			//	V.Position[1] = position.y;
			//	V.Position[2] = position.z;
			//	V.Normals = {normal.x, normal.y, normal.z};
			//	V.UVs = {uv.x, uv.y};
			//	

			//	const uint32_t next = static_cast<uint32_t>(meshData.Vertices.size()) - part.BaseVertex;
			//	const auto [it, isNew] = seen.try_emplace(V, next);
			//	if (isNew)
			//		meshData.Vertices.push_back(V);

			//	remap[i] = it->second;

			//}

			//if (seen.size() > 65535)
			//	AssetPipeline::Logger::Info("ERROR: this part has too many vertices for 16-bit indices");

			////meshData.Indices.insert(meshData.Indices.end(), Mesh.Indices.begin(), Mesh.Indices.end());

			//for (uint32_t index : Mesh.Indices)
			//{
			//	meshData.Indices.push_back(static_cast<uint16_t>(remap[index]));
			//}
		}

		MeshHeader header;
		memcpy(header.Magic, "Mesh", 4);
		header.Version = 1;
		header.IndexSize = sizeof(uint16_t);
		header.VertexSize = skinned ? sizeof(SkinnedVertex) : sizeof(Vertex);
		header.VerticesCount = static_cast<uint32_t>(skinned ? meshData.SkinnedVertices.size() : meshData.Vertices.size());
		header.IndicesCount = static_cast<uint32_t>(meshData.Indices.size());
		header.SubMeshCount = static_cast<uint32_t>(meshData.SubMeshes.size());

		//meshData.Vertices.reserve(meshData.Vertices.size() + Mesh.Positions.size());
		//meshData.Indices.reserve(meshData.Indices.size() + Mesh.Indices.size());
		return CookedMesh{ header, meshData };
	}
	Result<RigData> AssetCooker::CookRig(const SkeletonIR& skeleton, RigDefinition& def)
	{
		const size_t count = skeleton.Joints.size();
		RigData out;

		const bool hasReference = !def.ReferenceTranslation.empty();
		if (hasReference && (def.ReferenceTranslation.size() != count || def.ReferenceRotation.size() != count))
			return Error{ "Reference pose has a different joint count than the skeleton" };

		std::vector<glm::mat4> model(count);

		for (size_t j = 0; j < count; ++j)
		{
			const JointIR& joint = skeleton.Joints[j];
			const glm::vec3 t = hasReference ? def.ReferenceTranslation[j] : joint.Translation;
			const glm::quat r = glm::normalize(hasReference ? def.ReferenceRotation[j] : joint.Rotation);

			out.Reference.push_back({ { t.x, t.y, t.z },{ r.x, r.y, r.z, r.w } });

			const glm::mat4 parent = joint.Parent == -1 ? joint.ParentWorld : model[joint.Parent];
			model[j] = parent * RigMath::LocalMatrix(t, r, joint.Scale);
		}


		// Bone names -> joint indices
		std::unordered_map<std::string, int> indexOf;
		for (size_t j = 0; j < count; ++j)
			indexOf[skeleton.Joints[j].Name] = int(j);

		auto parentModel = [&](int j) { const JointIR& joint = skeleton.Joints[j]; return joint.Parent == -1 ? joint.ParentWorld : model[joint.Parent]; };
		auto toOwnSpace = [&](int j, glm::vec3 v) { return glm::normalize(glm::transpose(RigMath::RotationOf(model[j])) * v); };
		auto toParent = [&](int j, glm::vec3 v) { return glm::normalize(glm::transpose(RigMath::RotationOf(parentModel(j))) * v); };

		std::unordered_set<std::string> names; // chains and controls share one set of names

		// 2. Controls
		for (const ControlDef& c : def.Controls)
		{
			if (!names.insert(c.Name).second)
				return Error{ "Two chains or controls are called " + c.Name };

			const auto bone = indexOf.find(c.Bone);
			if (bone == indexOf.end())
				return Error{ "Control " + c.Name + ": no bone called " + c.Bone };
			if (c.Name.size() >= sizeof(ControlData::Name))
				return Error{ "Control name " + c.Name + " is longer than 31 characters" };

			ControlData control{};                               // {} zeroes everything, so the name ends in '\0'
			memcpy(control.Name, c.Name.data(), c.Name.size());
			control.Joint = static_cast<uint16_t>(bone->second);
			control.Type = c.Type;

			glm::vec3 axis;
			if (c.Type == ControlType::Rotate)
			{
				axis = toOwnSpace(bone->second, c.Axis);         // turn around the bone's own axis, wherever the bone is
			}
			else
			{
				// Translation is in the parent's units: one model unit along the axis is this much
				const float parentScale = glm::length(glm::vec3(parentModel(bone->second)[0]));
				axis = toParent(bone->second, c.Axis) / parentScale;
			}
			control.Axis[0] = axis.x;
			control.Axis[1] = axis.y;
			control.Axis[2] = axis.z;

			out.Controls.push_back(control);
		}

		if (count > 0xFFFF || out.Chains.size() > 0xFFFF || out.ChainJoints.size() > 0xFFFF || out.Controls.size() > 0xFFFF)
			return Error{ "Rig is too big for 16-bit counts" };

		memcpy(out.Header.Magic, "Rig_", 4);
		out.Header.Version = 1;
		out.Header.JointCount = static_cast<uint16_t>(count);
		out.Header.ChainCount = static_cast<uint16_t>(out.Chains.size());
		out.Header.ChainJointCount = static_cast<uint16_t>(out.ChainJoints.size());
		out.Header.ControlCount = static_cast<uint16_t>(out.Controls.size());
		return out;
	}
}