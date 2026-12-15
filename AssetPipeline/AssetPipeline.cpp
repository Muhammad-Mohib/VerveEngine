#include "Logger.h"
#include "Result.h"

using namespace AssetPipeline;


AssetPipeline::Result<int> Test()
{
	return AssetPipeline::Error{ "Code broke errored!" };
}

int main()
{
	auto x = Test();
	if (x.IsError())
	{
		std::cout << "Yes error" << x.GetError().Message;
	}

	return 0;
}