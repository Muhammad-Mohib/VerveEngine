#pragma once

#include<iostream>
#include<string_view>
#include<string>

namespace AssetPipeline
{
	enum class LogLevel
	{
		Info,
		Warning,
		Error
	};

	class Logger
	{
	public:
		static void Info(std::string_view Message)
		{
			Log(LogLevel::Info, Message);
		}
		static void Warning(std::string_view Warning)
		{
			Log(LogLevel::Warning, Warning);
		}
		static void Error(std::string_view Error)
		{
			Log(LogLevel::Error, Error);
		}
	private:
		static void Log(LogLevel Level, std::string_view Message)
		{
			switch (Level)
			{
				case LogLevel::Info:
					std::cout << "[INFO] ";
					break;
				case LogLevel::Warning:
					std::cout << "[WARNING] ";
					break;
				case LogLevel::Error:
					std::cout << "[ERROR] ";
					break;
			}

			std::cout << Message << "\n";
		}
	};
}