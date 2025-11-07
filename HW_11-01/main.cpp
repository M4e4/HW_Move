#include <vector>
#include <iostream>

template<typename T>
std::vector<T>& move_vectors(std::vector<T>& destination, std::vector<T>& source)
{
	destination = std::move(source);
	return destination;
}

int main()
{
	std::vector <std::string> one = { "test_string1", "test_string2" };
	std::vector <std::string> two;



	std::cout << "Vector one: ";
	for (auto value : one)
	{
		std::cout << value << ' ';
	} 
	std::cout << std::endl;

	std::cout << "Vector two: ";
	for (auto value : two)
	{
		std::cout << value << ' ';
	}
	std::cout << std::endl;



	move_vectors(two, one);



	std::cout << "Vector one: ";
	for (auto value : one)
	{
		std::cout << value << ' ';
	}
	std::cout << std::endl;

	std::cout << "Vector two: ";
	for (auto value : two)
	{
		std::cout << value << ' ';
	}
	std::cout << std::endl;



	return EXIT_SUCCESS;
}