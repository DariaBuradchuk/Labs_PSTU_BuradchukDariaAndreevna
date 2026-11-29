#include <iostream>
using namespace std;

int main()
{
	int a = 5, b = 8;
	int& r = a; // r — ссылка на a
	int& s = a; // s — ссылка на a
	int copy = a;
	r = b; // т.к. r - ссылка на a, то a теперь равняется 8
	s += 2; // a + 2, a = 10
	b = copy; // b = 5, т.к. переменная copy содержит изначальное значение a
	cout << a << " " << b << " " << r << " " << s << " " << copy;
	return 0;
}