#include "AssetReader.h"
#include <fstream>
#include <iostream>

MeshBin AssetReader::ReadMeshBin(const std::filesystem::path& path)
{
    std::ifstream file(path, std::ios::binary);
    
    MeshData meshData;

    if (!file) {
        std::cerr << "Failed to open file.\n";
        return MeshBin();
    }

    MeshHeader header{};
    file.read(reinterpret_cast<char*> (&header), sizeof(header));

    const uint64_t vertexBytes = uint64_t(header.VerticesCount) * header.VertexSize;
    const uint64_t indexBytes = uint64_t(header.IndicesCount) * header.IndexSize;
    
    meshData.SubMeshes.resize(header.SubMeshCount);
    meshData.Vertices.resize(size_t(header.VerticesCount));
    meshData.Indices.resize(header.IndicesCount);

    file.read((char*)meshData.SubMeshes.data(), header.SubMeshCount * sizeof(SubMesh));
    file.read(reinterpret_cast<char*> (meshData.Vertices.data()), vertexBytes);
    file.read(reinterpret_cast<char*> (meshData.Indices.data()), indexBytes);

    return MeshBin{header, meshData};
}
