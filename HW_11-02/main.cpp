#include <string>
#include <iostream>

class BigInteger
{
public:
	BigInteger() {}



	BigInteger(std::string number) : digit(std::move(number)) {}



	BigInteger(BigInteger&& other) noexcept : digit(std::move(other.digit)) {}



	BigInteger& operator=(BigInteger&& other) noexcept
	{
		if (&other != this)
		{
			digit = std::move(other.digit);
		}

		return *this;
	}



	BigInteger operator+(const BigInteger& other) const
	{
		std::string result{};
		size_t sizeA{ digit.size() };
		size_t sizeB{ other.digit.size() };
		size_t size{ sizeA > sizeB ? sizeA : sizeB };

		int transfer{};

		for (int i{}; i < size || transfer; ++i)
		{
			int sum{ transfer };

			if (i < sizeA) sum += charToDigit(digit[sizeA - i - 1]);
			if (i < sizeB) sum += charToDigit(other.digit[sizeB - i - 1]);

			result.push_back(sum % 10 + '0');

			transfer = sum / 10;
		}

		return BigInteger(flip(result));
	}



	BigInteger operator*(int multiplier) const
	{
		std::string result{};
		size_t size{ digit.size() };
		int transfer{};

		for (int i{}; i < size || transfer; ++i)
		{
			int sum{ transfer + (i < size ? charToDigit(digit[size - i - 1]) * multiplier : 0) };

			result.push_back(sum % 10 + '0');

			transfer = sum / 10;
		}

		return BigInteger(flip(result));
	}



	friend std::ostream& operator<<(std::ostream& stream, const BigInteger& other)
	{
		stream << other.digit;
		return stream;
	}



private:
	int charToDigit(char ch) const
	{
		unsigned int num = ch - '0';

		return (num < 10) ? num : num % 10;
	}



	std::string& flip(std::string& str) const
	{
		size_t size{ str.size() };

		for (int i{}; i < size >> 1; ++i)
		{
			std::swap(str[i], str[size - i - 1]);
		}

		return str;
	}



private:
	std::string digit;
};

int main()
{
	BigInteger bInt1("123456789");
	BigInteger bInt2("987654321");

	BigInteger bInt3(bInt1 + bInt2);

	std::cout << bInt3 * 123456789;

	return EXIT_SUCCESS;
}