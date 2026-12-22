#include "AssetReader.h"
#include <fstream>
#include <iostream>
#include "../Shared/SkinnedVertex.h"
#include "../Shared/RigMath.h"

SkeletonBin AssetReader::ReadSkelBin(const std::filesystem::path& path)
{
    std::ifstream file(path, std::ios::binary);

    if (!file) {
        std::cerr << "Failed to open file.\n";
        return SkeletonBin();
    }

    SkeletonBin skeletonData;

    file.read(reinterpret_cast<char*> (&skeletonData.header), sizeof(skeletonData.header));

    const SkeletonHeader& h = skeletonData.header;

    skeletonData.joints.resize(h.JointCount);

    file.read(reinterpret_cast<char*> (skeletonData.joints.data()), h.JointCount * sizeof(JointData));

    return skeletonData;
}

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


    meshData.SubMeshes.resize(header.SubMeshCount);

    file.read((char*)meshData.SubMeshes.data(), header.SubMeshCount * sizeof(SubMesh));

    if (header.VertexSize == sizeof(SkinnedVertex))
    {
        meshData.SkinnedVertices.resize(header.VerticesCount);
        file.read(reinterpret_cast<char*>(meshData.SkinnedVertices.data()), header.VerticesCount * sizeof(SkinnedVertex));
    }
    else if (header.VertexSize == sizeof(Vertex))
    {
        meshData.Vertices.resize(header.VerticesCount);
        file.read(reinterpret_cast<char*>(meshData.Vertices.data()), header.VerticesCount * sizeof(Vertex));
    }
    else
    {
        std::cerr << "Unknown vertex size\n";
        return MeshBin();
    }

    meshData.Indices.resize(header.IndicesCount);

    file.read(reinterpret_cast<char*> (meshData.Indices.data()), header.IndicesCount * sizeof(meshData.Indices[0]));

    return MeshBin{header, meshData};
}
