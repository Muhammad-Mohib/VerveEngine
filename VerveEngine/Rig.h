#pragma once
#include "../Shared/RigFormat.h"
#include <vector>
#include "../Shared/SkeletonHeader.h"
#include "Pose.h"

class Rig
{
public:
	bool Load(const RigData& data, const SkeletonHeader& skeletonHeader, std::vector<JointData> joints);

	std::vector<JointPose> ReferencePose() const;


	// -1 if this model doesn't have it; ApplyControl does nothing with -1
	int FindControl(std::string_view name) const;

	// Moves the control's bone on top of what the pose already has.
	// Rotate controls: amount in degrees. Translate controls: amount in model units (metres for glTF).
	void ApplyControl(std::vector<JointPose>& pose, int control, float amount) const;
private:
	std::vector<int32_t>     m_Parents;              // needed by IK in Step 5
	glm::mat4                m_Root = glm::mat4(1.0f);
	std::vector<JointPose>   m_Reference;
	std::vector<ChainData>   m_Chains;
	std::vector<uint16_t>    m_ChainJoints;
	std::vector<ControlData> m_Controls;
};