#include "Pose.h"

std::vector<JointPose> Pose::BindPose(const SkeletonBin& skeleton)
{
	std::vector<JointPose> pose;
	pose.reserve(skeleton.joints.size());

	for (const JointData& joint : skeleton.joints)
	{
		pose.push_back({
			glm::make_vec3(joint.Translation),
			glm::quat(joint.Rotation[3], joint.Rotation[0], joint.Rotation[1], joint.Rotation[2]),
			glm::make_vec3(joint.Scale)
			});
	}

	return pose;
}

std::vector<glm::mat4> Pose::ComputeSkinMatrices(const SkeletonBin& skeleton, std::vector<JointPose>& pose)
{
	const size_t count = skeleton.joints.size();
	const glm::mat4 root = glm::make_mat4(skeleton.header.RootTransform);

	std::vector<glm::mat4> model(count);
	std::vector<glm::mat4> skin(count);

	for (size_t i = 0;i < count;++i)
	{
		const JointData& joint = skeleton.joints[i];
		const JointPose& p = pose[i];

		const glm::mat4 local = glm::translate(glm::mat4(1.0f), p.Translation)
			* glm::mat4_cast(p.Rotation)
			* glm::scale(glm::mat4(1.0f), p.Scale);

		model[i] = (joint.Parent == -1 ? root : model[joint.Parent]) * local;
		skin[i] = model[i] * glm::make_mat4(joint.InverseBind);
	}
	return skin;
}
