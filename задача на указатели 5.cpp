#include <iostream>
using namespace std;

int main()
{
	int a = 2, b = 5, c = 8;
	int* p = &a; // p - указатель для a
	int& r = a; // r - ссылка на a
	int copy = *p; // переменная copy сохранила значение a, copy = 2
	*p = b; // b = a
	p = &c; // p - ссылка на c
	r = *p; // c = a, теперь a = 8
	*p = b + copy; // b + copy = a + b = 2 + 2, c = 7
	p = &b; // p - ссылка на b
	*p = r - copy; // b - copy, b = 6
	r++; // увеличили a на 1, теперь a = 9
	cout << a << " " << b << " " << c << " " << copy;
	return 0;
}