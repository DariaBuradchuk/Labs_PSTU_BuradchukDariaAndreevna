#include <iostream>
#include <clocale>
using namespace std;

int main()
{
	int n, i, j;
	cin >> n;
	for (i = 0; i < n; ++i)
	{
		for (j = 0; j <= n; ++j)
		{
			cout << ' ';
		}
		for (j = 1; j <= 1 + (i - 1) * 2; ++j)
		{
			cout << '*';
		}
		cout << endl;
	}
	return 0;
}