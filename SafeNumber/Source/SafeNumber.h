#pragma once
#include <cstdint>
#include <type_traits>
#include <stdexcept>
#include <format>
		
namespace Ikea400
{

	class SafeNumberUnallowedNegative : public std::runtime_error {
	public:
		using _Mybase = std::runtime_error;

		explicit SafeNumberUnallowedNegative(const std::string& _Message) : _Mybase(_Message.c_str()) {}

		explicit SafeNumberUnallowedNegative(const char* _Message) : _Mybase(_Message) {}
	};

	class SafeNumberOverflow : public std::runtime_error {
		public:
		using _Mybase = std::runtime_error;
		explicit SafeNumberOverflow(const std::string& _Message) : _Mybase(_Message.c_str()) {}
		explicit SafeNumberOverflow(const char* _Message) : _Mybase(_Message) {}
	};

	template<typename T, bool ALLOW_NEGATIVE = true>
		requires std::is_integral_v<T> || std::is_floating_point_v<T>
	class SafeNumber
	{
	public:
		SafeNumber() = default;
		SafeNumber(T value) : m_Value(value) {
			if constexpr (!ALLOW_NEGATIVE) {
				if (value < 0) {
					throw SafeNumberUnallowedNegative(std::format("Negative value not allowed value:{}", value));
				}
			}
		}

		SafeNumber(const SafeNumber& other) = default;

		SafeNumber& operator=(const SafeNumber& other) = default;
		SafeNUmber& operator+(const SafeNumber& other) {

		}

		T Get() const {
			return m_Value;
		}

	private:
		T m_Value = {};

	};
}

