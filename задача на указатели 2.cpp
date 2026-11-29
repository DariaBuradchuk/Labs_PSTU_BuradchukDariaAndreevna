#include <iostream>
using namespace std;

int main()
{
	int a = 12;
	int* ptr = &a; // ptr хранит адрес переменной a
	int copy = *ptr; // переменная copy хранит значение ptr
	(*ptr)++; // увеличиваем указатель ptr на 1, теперь a = 13
	std::cout << a << " " << copy;
	return 0;
}