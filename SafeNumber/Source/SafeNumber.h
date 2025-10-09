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

	class SafeNumberUnallowedNegative : SafeNumberException {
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

	template<NumberType T, bool ALLOW_NEGATIVE = true>
	class SafeNumber
	{
	public:
		inline SafeNumber() = default;
		inline SafeNumber(T value) : m_Value(value) {
			if constexpr (!ALLOW_NEGATIVE) {
				if (value < 0) {
					throw SafeNumberUnallowedNegative(std::format("Negative value not allowed value:{}", value));
				}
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

			if constexpr (!ALLOW_NEGATIVE) {
				if (static_cast<T>(value) < 0) {
					throw SafeNumberUnallowedNegative("Negative value not allowed");
				}
			}
		}

		inline SafeNumber(const SafeNumber& other) = default;

		inline SafeNumber operator+(const SafeNumber& other) const;
		inline SafeNumber operator-(const SafeNumber& other) const;
		inline SafeNumber operator*(const SafeNumber& other) const;
		inline SafeNumber operator/(const SafeNumber& other) const;
		inline SafeNumber operator-() const {
			if constexpr (!ALLOW_NEGATIVE) {
				if (m_Value != 0) {
					throw SafeNumberUnallowedNegative("Negation results in negative value");
				}
			}
			return SafeNumber(-m_Value);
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

	private:
		T m_Value = {};

	};

	template<NumberType T, bool N>
	inline SafeNumber<T, N> SafeNumber<T, N>::operator+(const SafeNumber<T, N>& other) const
	{
		if ((m_Value > 0 && other.m_Value > 0 && m_Value > std::numeric_limits<T>::max() - other.m_Value) ||
			(m_Value < 0 && other.m_Value < 0 && m_Value < std::numeric_limits<T>::min() - other.m_Value)) {
			throw SafeNumberOverflow("Addition overflow");
		}

		return SafeNumber(m_Value + other.m_Value);
	}

	template<NumberType T, bool ALLOW_NEGATIVE>
	inline SafeNumber<T, ALLOW_NEGATIVE> SafeNumber<T, ALLOW_NEGATIVE>::operator-(const SafeNumber<T, ALLOW_NEGATIVE>& other) const
	{
		// Compute subtraction safely: a - b == a + (-b)
		if constexpr (std::is_signed_v<T>) {
			// Positive overflow: large positive minus large negative
			if (m_Value > 0 && other.m_Value < 0 &&
				m_Value > std::numeric_limits<T>::max() + other.m_Value)
			{
				throw SafeNumberOverflow("Subtraction overflow");
			}
			// Negative overflow: large negative minus large positive
			if (m_Value < 0 && other.m_Value > 0 &&
				m_Value < std::numeric_limits<T>::min() + other.m_Value)
			{
				throw SafeNumberOverflow("Subtraction overflow");
			}
		}
		else {
			// Unsigned underflow
			if (m_Value < other.m_Value) {
				throw SafeNumberOverflow("Unsigned subtraction underflow");
			}
		}

		return SafeNumber(m_Value - other.m_Value);
	}


	template<NumberType T, bool N>
	inline SafeNumber<T, N> SafeNumber<T, N>::operator*(const SafeNumber<T, N>& other) const
	{
		// Handle trivial zero case early to avoid unnecessary checks
		if (m_Value == 0 || other.m_Value == 0)
			return SafeNumber(0);

		// Check overflow
		if constexpr (std::is_signed_v<T>) {
			// Positive overflow check
			if (m_Value > 0) {
				if (other.m_Value > 0 && m_Value > std::numeric_limits<T>::max() / other.m_Value)
					throw SafeNumberOverflow("Multiplication overflow");
				if (other.m_Value < 0 && other.m_Value < std::numeric_limits<T>::min() / m_Value)
					throw SafeNumberOverflow("Multiplication overflow");
			}
			else { // m_Value < 0
				if (other.m_Value > 0 && m_Value < std::numeric_limits<T>::min() / other.m_Value)
					throw SafeNumberOverflow("Multiplication overflow");
				if (other.m_Value < 0 && m_Value < std::numeric_limits<T>::max() / other.m_Value)
					throw SafeNumberOverflow("Multiplication overflow");
			}
		}
		else {
			// Unsigned type overflow check
			if (other.m_Value != 0 && m_Value > std::numeric_limits<T>::max() / other.m_Value)
				throw SafeNumberOverflow("Multiplication overflow");
		}

		return SafeNumber(m_Value * other.m_Value);
	}

	template<NumberType T, bool ALLOW_NEGATIVE>
	inline SafeNumber<T, ALLOW_NEGATIVE> SafeNumber<T, ALLOW_NEGATIVE>::operator/(const SafeNumber<T, ALLOW_NEGATIVE>& other) const
	{
	    if (other.m_Value == 0) {
	        throw SafeNumberOverflow("Division by zero");
	    }

	    if constexpr (std::is_signed_v<T>) {
	        // Check for signed division overflow: INT_MIN / -1
	        if (m_Value == std::numeric_limits<T>::min() && other.m_Value == -1) {
	            throw SafeNumberOverflow("Division overflow");
	        }
	    }

	    return SafeNumber(m_Value / other.m_Value);
	}
} // namespace Ikea400

