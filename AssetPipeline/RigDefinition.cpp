#include "RigDefinition.h"
#include<nlohmann/json.hpp>
#include <fstream>

using Json = nlohmann::json;

// [x, y, z] -> vec3. False if it isn't three numbers, or if it's all zeros
static bool ReadVec3(const Json& value, glm::vec3& out)
{
	if (!value.is_array() || value.size() != 3)
		return false;
	for (int i = 0; i < 3; ++i)
	{
		if (!value[i].is_number())
			return false;
		out[i] = value[i].get<float>();
	}
	return glm::length(out) > 0.0f;
}

AssetPipeline::Result<RigDefinition> LoadRigDefinition(const std::filesystem::path& path)
{
	std::ifstream file(path);
	if (!file)
		return AssetPipeline::Error{ "Can't open " + path.string() };

	const Json root = Json::parse(file, nullptr, false); // false: no exceptions, gives 'discarded' on bad JSON
	if (root.is_discarded() || !root.is_object())
		return AssetPipeline::Error{ path.string() + " isn't valid JSON" };

	RigDefinition def;
	try // a field with the wrong type (say "name": 5) throws; turn that into an error
	{
		if (root.contains("forward") && !ReadVec3(root["forward"], def.Forward))
			return AssetPipeline::Error{ "\"forward\" must be [x, y, z]" };

		const Json controls = root.value("controls", Json::array());
		for (const Json& c : controls)
		{
			if (!c.is_object())
				return AssetPipeline::Error{ "Every entry in \"controls\" must be an object" };

			ControlDef control;
			control.Name = c.value("name", "");
			control.Bone = c.value("bone", "");
			if (control.Name.empty() || control.Bone.empty())
				return AssetPipeline::Error{ "Every control needs \"name\" and \"bone\"" };

			const std::string type = c.value("type", "rotate");
			if (type == "rotate")         control.Type = ControlType::Rotate;
			else if (type == "translate") control.Type = ControlType::Translate;
			else return AssetPipeline::Error{ "Control " + control.Name + ": \"type\" must be \"rotate\" or \"translate\"" };

			if (!c.contains("axis") || !ReadVec3(c["axis"], control.Axis))
				return AssetPipeline::Error{ "Control " + control.Name + ": needs \"axis\": [x, y, z]" };

			def.Controls.push_back(control);
		}
	}
	catch (const Json::exception& e)
	{
		return AssetPipeline::Error{ path.string() + ": " + e.what() };
	}

	return def;
}