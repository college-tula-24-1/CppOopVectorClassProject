#include <iostream>
#include "Vector.h"

int main()
{
	Vector<int> v(5, 0);

	for (int i{}; i < v.Size(); i++)
		std::cout << v[i] << " ";
	std::cout << "\n";

	for (int i{}; i < v.Size(); i++)
		v[i] = (i + 1) * 10;

	for (int i{}; i < v.Size(); i++)
		std::cout << v[i] << " ";
	std::cout << "\n";

	v.PushBack(100);

	for (int i{}; i < v.Size(); i++)
		std::cout << v[i] << " ";
	std::cout << "\n";

	v.Insert(200, 2);
	v.Insert(300, 2);

	for (int i{}; i < v.Size(); i++)
		std::cout << v[i] << " ";
	std::cout << "\n";

	for (int p{}; p < 5; p++)
	{
		std::cout << v.Remove(2) << "\n";

		for (int i{}; i < v.Size(); i++)
			std::cout << v[i] << " ";
		std::cout << "\n";
	}

	

	
}
