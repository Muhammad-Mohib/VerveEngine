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

RigData AssetReader::ReadRigBin(const std::filesystem::path& path)
{
    std::ifstream file(path, std::ios::binary);
    RigData rigData;
    RigHeader& h = rigData.Header;
    file.read(reinterpret_cast<char*>(&h), sizeof(h));

    const uint64_t expected = sizeof(RigHeader)
        + uint64_t(h.JointCount) * sizeof(RigJointPose)
        + uint64_t(h.ChainCount) * sizeof(ChainData)
        + uint64_t(h.ChainJointCount) * sizeof(uint16_t)
        + uint64_t(h.ControlCount) * sizeof(ControlData);
    if (std::filesystem::file_size(path) != expected)
    {
        std::cerr << "Rig file size doesn't match its header.\n";
        return RigData();
    }

    rigData.Reference.resize(h.JointCount);
    rigData.Chains.resize(h.ChainCount);
    rigData.ChainJoints.resize(h.ChainJointCount);
    rigData.Controls.resize(h.ControlCount);
    file.read(reinterpret_cast<char*>(rigData.Reference.data()), rigData.Reference.size() * sizeof(rigData.Reference[0]));
    file.read(reinterpret_cast<char*>(rigData.Chains.data()), rigData.Chains.size() * sizeof(rigData.Chains[0]));
    file.read(reinterpret_cast<char*>(rigData.ChainJoints.data()), rigData.ChainJoints.size() * sizeof(rigData.ChainJoints[0]));
    file.read(reinterpret_cast<char*>(rigData.Controls.data()), rigData.Controls.size() * sizeof(rigData.Controls[0]));
    
    if (!file)
    {
        std::cerr << "Rig file ended early.\n";
        return RigData();
    }

    for (ChainData& chain : rigData.Chains)
    {
        chain.Name[sizeof(chain.Name) - 1] = '\0';
        if (chain.JointCount == 0 || uint32_t(chain.FirstJoint) + chain.JointCount > h.ChainJointCount || chain.KeepTipRotation > 1)
        {
            std::cerr << "Rig chain " << chain.Name << " is broken.\n";
            return RigData();
        }
    }
    for (uint16_t joint : rigData.ChainJoints)
        if (joint >= h.JointCount)
        {
            std::cerr << "Rig chain joint out of range.\n";
            return RigData();
        }
    for (ControlData& control : rigData.Controls)
    {
        control.Name[sizeof(control.Name) - 1] = '\0';
        if (control.Joint >= h.JointCount || uint8_t(control.Type) > uint8_t(ControlType::Translate))
        {
            std::cerr << "Rig control " << control.Name << " is broken.\n";
            return RigData();
        }
    }

    return rigData;
}
