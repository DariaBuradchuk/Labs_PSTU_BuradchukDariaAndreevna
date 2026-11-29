#include <iostream>
using namespace std;

int main()
{
	int a = 10;
	int b = 20;
	int& r = a; // r — ссылка на a
	r = b; // присваиваем значение b переменной a: теперь a равно 20
	r++; // увеличиваем r на 1: т. к. r - ссылка на a, теперь a равно 21
	std::cout << a << " " << b;
	return 0;
}