#include "Rig.h"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <string>
#include <vector>
#include "Pose.h"

bool Rig::Load(const RigData& data, const SkeletonHeader& skeletonHeader, std::vector<JointData> joints)
{
	if (data.Header.JointCount != joints.size())
		return false;

	m_Parents.clear();
	m_Reference.clear();

	for (size_t j = 0; j < joints.size(); ++j)
	{
		const JointData& joint = joints[j];
		const RigJointPose& ref = data.Reference[j];

		m_Parents.push_back(joint.Parent);
		m_Reference.push_back({
			glm::make_vec3(ref.Translation),
			glm::quat(ref.Rotation[3], ref.Rotation[0], ref.Rotation[1], ref.Rotation[2]), // file is x, y, z, w
			glm::make_vec3(joint.Scale) });                                                 // scale comes from the skeleton
	}

	m_Root = glm::make_mat4(skeletonHeader.RootTransform);
	m_Chains = data.Chains;
	m_ChainJoints = data.ChainJoints;
	m_Controls = data.Controls;
	return true;
}

std::vector<JointPose> Rig::ReferencePose() const
{
	return m_Reference;
}

int Rig::FindControl(std::string_view name) const
{
	for (size_t i = 0; i < m_Controls.size(); ++i)
		if (name == m_Controls[i].Name)
			return int(i);
	return -1;
}

void Rig::ApplyControl(std::vector<JointPose>& pose, int control, float amount) const
{
	if (control < 0 || control >= int(m_Controls.size()))
		return;

	const ControlData& c = m_Controls[control];
	const glm::vec3 axis = glm::make_vec3(c.Axis);
	JointPose& joint = pose[c.Joint];

	if (c.Type == ControlType::Rotate)
		joint.Rotation = glm::normalize(joint.Rotation * glm::angleAxis(glm::radians(amount), axis));
	else
		joint.Translation += axis * amount;
}