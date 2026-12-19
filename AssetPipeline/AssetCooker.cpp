#include "AssetCooker.h"
#include<fstream>

namespace AssetPipeline
{
	Result<CookedMesh> AssetCooker::CookMesh(MeshIR& Mesh)
	{
		auto path = "C:\\Users\\mohib\\source\\repos\\VerveEngine\\AssetPipeline\\meshone.meshbin";

		MeshHeader header;
		memcpy(header.Magic, "Mesh", 4);
		header.Version = 1;
		header.IndexSize = sizeof(uint16_t);
		header.VertexSize = 3*sizeof(float);
		header.VerticesCount = Mesh.Positions.size();
		header.IndicesCount = Mesh.Indices.size();

		MeshData meshData;
		
		meshData.Vertices.reserve(meshData.Vertices.size() + Mesh.Positions.size());

		for (const auto& Position: Mesh.Positions)
		{
			meshData.Vertices.emplace_back(Vertex{Position.x, Position.y, Position.z});
		}

		meshData.Indices.reserve(meshData.Indices.size() + Mesh.Indices.size());
		meshData.Indices.insert(meshData.Indices.end(), Mesh.Indices.begin(), Mesh.Indices.end());
		return CookedMesh{header, meshData};
	}
}