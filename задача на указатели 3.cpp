#include <iostream>
using namespace std;

int main()
{
	int a = 4, b = 9;
	int* p = &a; // p - указатель для a
	int* q = p;
	int& r = *p; // r - ссылка на p
	p = &b; // p  указывает на b
	*q += *p; // т.к. q указывает на a, а p указывает на b, то a = 13
	*p = r - 3; // b = a - 3, b = 10
	q = p;
	*q += r; // b += a, b = 23
	cout << a << " " << b << " " << r;
	return 0;
}