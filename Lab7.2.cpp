#include <iostream>
using namespace std;
int sum(const int* arr, int count)
{
    int s = 0;
    for (int i = 0; i < count; i += 2)
    {
        s += arr[i] * arr[i + 1];
    }
    return s;
}
int main()
{
    int a8[] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    int a10[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    int a12[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    cout << "sum(8)  = " << sum(a8, 8) << endl;
    cout << "sum(10)  = " << sum(a10, 10) << endl;
    cout << "sum(12)  = " << sum(a12, 12) << endl;
    return 0;
}