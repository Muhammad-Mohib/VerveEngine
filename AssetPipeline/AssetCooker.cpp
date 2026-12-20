#include "AssetCooker.h"
#include<fstream>

namespace AssetPipeline
{
	Result<CookedMesh> AssetCooker::CookMesh(const std::vector<MeshIR>& Meshes)
	{

		MeshData meshData;

		for (auto& Mesh : Meshes)
		{
			SubMesh part{};
			part.FirstIndex = static_cast<uint32_t>(meshData.Indices.size());
			part.IndexCount = static_cast<uint32_t>(Mesh.Indices.size());
			part.BaseVertex = static_cast<uint32_t>(meshData.Vertices.size());
			meshData.SubMeshes.push_back(part);


			for (size_t i=0;i<Mesh.Positions.size();++i)
			{
				//meshData.Vertices.emplace_back(Vertex{ Position.x, Position.y, Position.z });
				const glm::vec3& position = Mesh.Positions[i];
				const glm::vec3& normal = i < Mesh.Normals.size() ? Mesh.Normals[i] : glm::vec3(0.0f, 1.0f, 0.0f);
				const glm::vec2& uv = i < Mesh.UVs.size() ? Mesh.UVs[i] : glm::vec2(0.0f);

				Vertex V;
				V.Position[0] = position.x;
				V.Position[1] = position.y;
				V.Position[2] = position.z;
				V.Normals = {normal.x, normal.y, normal.z};
				V.UVs = {uv.x, uv.y};
				meshData.Vertices.emplace_back(V);
			}
			meshData.Indices.insert(meshData.Indices.end(), Mesh.Indices.begin(), Mesh.Indices.end());
		}

		MeshHeader header;
		memcpy(header.Magic, "Mesh", 4);
		header.Version = 1;
		header.IndexSize = sizeof(uint16_t);
		header.VertexSize = sizeof(Vertex);
		header.VerticesCount = static_cast<uint32_t>(meshData.Vertices.size());
		header.IndicesCount = static_cast<uint32_t>(meshData.Indices.size());
		header.SubMeshCount = static_cast<uint32_t>(meshData.SubMeshes.size());

		//meshData.Vertices.reserve(meshData.Vertices.size() + Mesh.Positions.size());
		//meshData.Indices.reserve(meshData.Indices.size() + Mesh.Indices.size());
		return CookedMesh{header, meshData};
	}
}