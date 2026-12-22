//   RigHeader
//   RigJointPose  x JointCount       reference pose (bind pose, or e.g. a humanoid T-pose)
//   ChainData     x ChainCount
//   uint16_t      x ChainJointCount  joints of every chain, root to tip, back to back
//   ControlData   x ControlCount
#pragma once
#include <cstdint>
#include<vector>
struct RigHeader
{
	char Magic[4];
	uint8_t Version;
	uint8_t Padding;
	uint16_t JointCount;
	uint16_t ChainCount;
	uint16_t ChainJointCount;
	uint16_t ControlCount;
	uint16_t Padding2;
};

struct RigJointPose
{
	float Translation[3];
	float Rotation[4];
};

struct ChainData
{
	char Name[32];
	uint16_t FirstJoint;
	uint16_t JointCount;
	float Pole[3];
	float Aim[3];
	uint8_t KeepTipRotation;
	uint8_t Padding[3];
};

enum class ControlType : uint8_t
{
	Rotate,
	Translate
};

struct ControlData
{
	char Name[32];
	uint16_t Joint;
	ControlType Type;
	uint8_t Padding;
	float Axis[3];
};

struct RigData
{
	RigHeader Header{};
	std::vector<RigJointPose> Reference;
	std::vector<ChainData> Chains;
	std::vector<uint16_t> ChainJoints;
	std::vector<ControlData> Controls;
};

static_assert(sizeof(RigHeader) == 16);
static_assert(sizeof(RigJointPose) == 28);
static_assert(sizeof(ChainData) == 64);
static_assert(sizeof(ControlData) == 48);