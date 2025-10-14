#include "SafeNumber.h"

#include <iostream>


int main()
{
	std::cout << "SafeNumber\n";
	//try {
		using SafeInt = Ikea400::SafeNumber<int>;
		SafeInt a(2000);

		SafeInt result = a - 1984ull;
		std::cout << "a = " << *result << "\n";
	/*}
	catch (const Ikea400::SafeNumberException& ex) {
		std::cerr << "SafeNumber exception: " << ex.what() << "\n";
	}
	catch (const std::exception& ex) {
		std::cerr << "Standard exception: " << ex.what() << "\n";
	}
	catch (...) {
		std::cerr << "Unknown exception\n";
	}*/
}