#pragma once
#include <vector>
#include "../Shared/SkeletonHeader.h"

struct CookedSkeleton
{
	SkeletonHeader header;
	std::vector<JointData> joints;
};