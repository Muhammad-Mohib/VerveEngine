#include "AssetWriter.h"
#include <fstream>

namespace AssetPipeline
{
	void AssetWriter::WriteMesh(CookedMesh Mesh, const std::filesystem::path& Directory, const std::filesystem::path& Filename)
	{
		std::filesystem::path Path = Directory / Filename;
		std::ofstream file(Path, std::ios::binary);

		file.write((const char*)&Mesh.meshHeader, sizeof(Mesh.meshHeader));

		file.write((const char*)Mesh.meshData.SubMeshes.data(), Mesh.meshData.SubMeshes.size() * sizeof(SubMesh));
		//file.write((const char*)Mesh.meshData.Vertices.data(), Mesh.meshData.Vertices.size() * sizeof(Vertex));

		if (!Mesh.meshData.SkinnedVertices.empty())
		{
			file.write((const char*)Mesh.meshData.SkinnedVertices.data(), Mesh.meshData.SkinnedVertices.size() * sizeof(SkinnedVertex));
		}
		else
		{
			file.write((const char*)Mesh.meshData.Vertices.data(), Mesh.meshData.Vertices.size() * sizeof(Vertex));
		}

		file.write((const char*)Mesh.meshData.Indices.data(), Mesh.meshData.Indices.size() * sizeof(Mesh.meshData.Indices[0]));
	}
	void AssetWriter::WriteSkeleton(const CookedSkeleton& skeleton, const std::filesystem::path& directory, const std::string& fileName)
	{
		std::ofstream file(directory / fileName, std::ios::binary);
		file.write(reinterpret_cast<const char*>(&skeleton.header), sizeof(skeleton.header));
		file.write(reinterpret_cast<const char*>(skeleton.joints.data()), skeleton.joints.size() * sizeof(JointData));
	}
}
