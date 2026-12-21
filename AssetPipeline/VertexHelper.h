#pragma once
#include<vector>
#include "MeshIR.h"
#include "../Shared/Vertex.h"
#include "../Shared/SkinnedVertex.h"

template <typename V>
struct BytesHash
{
	size_t operator()(const V& v) const
	{
		return std::hash<std::string_view>{}({ reinterpret_cast<const char*>(&v), sizeof(V) });
	}
};

template <typename V>
struct BytesEqual
{
	bool operator()(const V& a, const V& b) const
	{
		return std::memcmp(&a, &b, sizeof(V)) == 0;
	}
};

// Adds one part's vertices without duplicates. Returns how many unique vertices it kept.
template <typename V>
static size_t AppendMerged(const std::vector<V>& raw, const std::vector<uint32_t>& rawIndices,
	std::vector<V>& vertices, std::vector<uint16_t>& indices)
{
	const size_t base = vertices.size();
	std::unordered_map<V, uint32_t, BytesHash<V>, BytesEqual<V>> seen;
	std::vector<uint32_t> remap(raw.size());

	for (size_t i = 0; i < raw.size(); ++i)
	{
		const uint32_t next = static_cast<uint32_t>(vertices.size() - base);
		const auto [it, isNew] = seen.try_emplace(raw[i], next);
		if (isNew)
			vertices.push_back(raw[i]);
		remap[i] = it->second;
	}

	for (uint32_t index : rawIndices)
		indices.push_back(static_cast<uint16_t>(remap[index]));

	return seen.size();
}

static Vertex MakeVertex(const MeshIR& mesh, size_t i)
{
	const glm::vec3& p = mesh.Positions[i];
	const glm::vec3  n = i < mesh.Normals.size() ? mesh.Normals[i] : glm::vec3(0.0f, 1.0f, 0.0f);
	const glm::vec2  uv = i < mesh.UVs.size() ? mesh.UVs[i] : glm::vec2(0.0f);
	return Vertex{ p.x, p.y, p.z, n.x, n.y, n.z, uv.x, uv.y };
}

// Makes the 4 weights add up to 1. Unused slots point at joint 0, so identical vertices still merge.
static bool SetSkin(SkinnedVertex& out, const glm::uvec4& joints, const glm::vec4& weights, size_t jointCount)
{
	const float sum = weights.x + weights.y + weights.z + weights.w;

	for (int k = 0; k < 4; ++k)
	{
		const float    w = sum > 0.0f ? weights[k] / sum : (k == 0 ? 1.0f : 0.0f); // no weights: follow the root
		const uint32_t j = (sum > 0.0f && w > 0.0f) ? joints[k] : 0;

		if (j >= jointCount)
			return false;

		out.Joints[k] = static_cast<uint8_t>(j);
		out.Weights[k] = w;
	}

	return true;
}