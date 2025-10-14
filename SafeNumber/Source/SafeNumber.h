#pragma once
#include <cstdint>
#include <type_traits>
#include <stdexcept>
#include <format>
#include <limits>

#include <iostream>

namespace Ikea400
{
	class SafeNumberException : public std::runtime_error {
	public:
		using _Mybase = std::runtime_error;
		explicit SafeNumberException(const std::string& _Message) : _Mybase(_Message.c_str()) {}
		explicit SafeNumberException(const char* _Message) : _Mybase(_Message) {}
	};

	class SafeNumberUnallowedNegative : public SafeNumberException {
	public:
		using _Mybase = SafeNumberException;

		explicit SafeNumberUnallowedNegative(const std::string& _Message) : _Mybase(_Message.c_str()) {}

		explicit SafeNumberUnallowedNegative(const char* _Message) : _Mybase(_Message) {}
	};

	class SafeNumberOverflow : public SafeNumberException {
	public:
		using _Mybase = SafeNumberException;
		explicit SafeNumberOverflow(const std::string& _Message) : _Mybase(_Message.c_str()) {}
		explicit SafeNumberOverflow(const char* _Message) : _Mybase(_Message) {}
	};

	class SafeNumberDivideByZero : public SafeNumberException {
	public:
		using _Mybase = SafeNumberException;
		explicit SafeNumberDivideByZero(const std::string& _Message) : _Mybase(_Message.c_str()) {}
		explicit SafeNumberDivideByZero(const char* _Message) : _Mybase(_Message) {}
	};

	template<typename T>
	concept NumberType = std::is_integral_v<T>;

	template<NumberType T, T MIN = std::numeric_limits<T>::min(), T MAX = std::numeric_limits<T>::max()>
	class SafeNumber
	{
	public:
		inline SafeNumber() = default;
		inline SafeNumber(T value) : m_Value(value) {
			if (value < MIN) {
				throw SafeNumberUnallowedNegative(std::format("Value below MIN: {}", value));
			}
			if (value > MAX) {
				throw SafeNumberOverflow(std::format("Value above MAX: {}", value));
			}
		}

        template<NumberType U>
		inline SafeNumber(U value) : m_Value(static_cast<T>(value)) {
			if constexpr (static_cast<size_t>(std::numeric_limits<T>::max()) < static_cast<size_t>(std::numeric_limits<U>::max())) {
				if (value > static_cast<U>(std::numeric_limits<T>::max())) {
					throw SafeNumberOverflow("Conversion overflow");
				}

				if constexpr (std::is_signed_v<U> && std::is_signed_v<T>) {
					if (value < static_cast<U>(std::numeric_limits<T>::min()))
						throw SafeNumberOverflow("Conversion overflow");
				}
			}

			if (static_cast<T>(value) < MIN) {
				throw SafeNumberUnallowedNegative("Value below MIN");
			}

			if (static_cast<T>(value) > MAX) {
				throw SafeNumberUnallowedNegative("Value above MAX");
			}
		}

		inline SafeNumber(const SafeNumber& other) = default;

		inline SafeNumber operator+(const SafeNumber& other) const;
		inline SafeNumber operator-(const SafeNumber& other) const;
		inline SafeNumber operator*(const SafeNumber& other) const;
		inline SafeNumber operator/(const SafeNumber& other) const;
		inline SafeNumber operator-() const {
			if (m_Value == 0) return SafeNumber(0);
			T neg = -m_Value;
			if (neg < MIN || neg > MAX) {
				throw SafeNumberUnallowedNegative("Negation out of bounds");
			}
			return SafeNumber(neg);
		}

		template<NumberType U> inline SafeNumber operator+(U other) const { return *this + SafeNumber(other); }
		template<NumberType U> inline SafeNumber operator-(U other) const { return *this - SafeNumber(other); }
		template<NumberType U> inline SafeNumber operator*(U other) const { return *this * SafeNumber(other); }
		template<NumberType U> inline SafeNumber operator/(U other) const { return *this / SafeNumber(other); }

		inline SafeNumber& operator=(const SafeNumber& other) = default;

		inline SafeNumber& operator+=(const SafeNumber& other)
		{
			*this = *this + other;
			return *this;
		}

		inline SafeNumber& operator-=(const SafeNumber& other)
		{
			*this = *this - other;
			return *this;
		}

		inline SafeNumber& operator*=(const SafeNumber& other)
		{
			*this = *this * other;
			return *this;
		}

		inline SafeNumber& operator/=(const SafeNumber& other)
		{
			*this = *this / other;
			return *this;
		}

		inline T operator*() const {
			return m_Value;
		}

		inline T Get() const {
			return m_Value;
		}
	private:
		T m_Value = {};
	};

	template<NumberType T, T MIN, T MAX>
	inline SafeNumber<T, MIN, MAX> SafeNumber<T, MIN, MAX>::operator+(const SafeNumber<T, MIN, MAX>& other) const
	{
		if ((m_Value > 0 && other.m_Value > 0 && m_Value > MAX - other.m_Value) ||
			(m_Value < 0 && other.m_Value < 0 && m_Value < MIN - other.m_Value)) {
			throw SafeNumberOverflow("Addition overflow");
		}
		T result = m_Value + other.m_Value;
		if (result < MIN || result > MAX) {
			throw SafeNumberOverflow("Addition out of bounds");
		}
		return SafeNumber(result);
	}

	template<NumberType T, T MIN, T MAX>
	inline SafeNumber<T, MIN, MAX> SafeNumber<T, MIN, MAX>::operator-(const SafeNumber<T, MIN, MAX>& other) const
	{
		if constexpr (std::is_signed_v<T>) {
			if (m_Value > 0 && other.m_Value < 0 &&
				m_Value > MAX + other.m_Value)
			{
				throw SafeNumberOverflow("Subtraction overflow");
			}
			if (m_Value < 0 && other.m_Value > 0 &&
				m_Value < MIN + other.m_Value)
			{
				throw SafeNumberOverflow("Subtraction overflow");
			}
		}
		else {
			if (m_Value < other.m_Value) {
				throw SafeNumberOverflow("Unsigned subtraction underflow");
			}
		}
		T result = m_Value - other.m_Value;
		if (result < MIN || result > MAX) {
			throw SafeNumberOverflow("Subtraction out of bounds");
		}
		return SafeNumber(result);
	}

	template<NumberType T, T MIN, T MAX>
	inline SafeNumber<T, MIN, MAX> SafeNumber<T, MIN, MAX>::operator*(const SafeNumber<T, MIN, MAX>& other) const
	{
		if (m_Value == 0 || other.m_Value == 0)
			return SafeNumber(0);

		if constexpr (std::is_signed_v<T>) {
			if (m_Value > 0) {
				if (other.m_Value > 0 && m_Value > MAX / other.m_Value)
					throw SafeNumberOverflow("Multiplication overflow");
				if (other.m_Value < 0 && other.m_Value < MIN / m_Value)
					throw SafeNumberOverflow("Multiplication overflow");
			}
			else {
				if (other.m_Value > 0 && m_Value < MIN / other.m_Value)
					throw SafeNumberOverflow("Multiplication overflow");
				if (other.m_Value < 0 && m_Value < MAX / other.m_Value)
					throw SafeNumberOverflow("Multiplication overflow");
			}
		}
		else {
			if (other.m_Value != 0 && m_Value > MAX / other.m_Value)
				throw SafeNumberOverflow("Multiplication overflow");
		}
		T result = m_Value * other.m_Value;
		if (result < MIN || result > MAX) {
			throw SafeNumberOverflow("Multiplication out of bounds");
		}
		return SafeNumber(result);
	}

	template<NumberType T, T MIN, T MAX>
	inline SafeNumber<T, MIN, MAX> SafeNumber<T, MIN, MAX>::operator/(const SafeNumber<T, MIN, MAX>& other) const
	{
		if (other.m_Value == 0) {
			throw SafeNumberOverflow("Division by zero");
		}
		if constexpr (std::is_signed_v<T>) {
			if (m_Value == MIN && other.m_Value == -1) {
				throw SafeNumberOverflow("Division overflow");
			}
		}
		T result = m_Value / other.m_Value;
		if (result < MIN || result > MAX) {
			throw SafeNumberOverflow("Division out of bounds");
		}
		return SafeNumber(result);
	}
} // namespace Ikea400
