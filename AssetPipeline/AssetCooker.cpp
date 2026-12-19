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


			for (const auto& Position : Mesh.Positions)
			{
				meshData.Vertices.emplace_back(Vertex{ Position.x, Position.y, Position.z });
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