#pragma once
#include <string>
#include <variant>
#include <utility>


// A function could either return 
// the defined type in the typename T
// or it could return an Error
namespace AssetPipeline
{
	struct Error
	{
		std::string Message;
	};

	template<typename T>
	class Result
	{
	public:
		Result(T value) : m_data(std::move(value))
		{
		}

		Result(Error error) : m_data(std::move(error))
		{
		}

		bool IsSuccess() const
		{
			return std::holds_alternative<T>(m_data);
		}

		bool IsError() const
		{
			return !IsSuccess();
		}

		T& Value()
		{
			return std::get<T>(m_data);
		}

		const T& Value() const
		{
			return std::get<T>(m_data);
		}

		const Error& GetError() const
		{
			return std::get<Error>(m_data);
		}

	private:
		std::variant<T, Error> m_data;
	};
}