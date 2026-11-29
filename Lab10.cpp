#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, "RU");
    int n;
    cout << "Размер массива: ";
    cin >> n;

    int* a = new int[n];

    cout << "Элементы массива: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    int number;
    cout << "Номер элемента для удаления: ";
    cin >> number;

    if (number < 1 || number > n)
    {
        cout << "Неверный номер" << endl;
        delete[] a;
        return 1;
    }

    for (int i = number - 1; i < n - 1; i++)
        a[i] = a[i + 1];

    n--;

    int k, position;
    cout << "Сколько элементов добавить: ";
    cin >> k;
    cout << "Номер позиции для вставки: ";
    cin >> position;

    if (k < 0 || position < 1 || position > n + 1)
    {
        cout << "Неверные данные" << endl;
        delete[] a;
        return 1;
    }

    int* b = new int[n + k];

    for (int i = 0; i < position - 1; i++)
        b[i] = a[i];

    cout << "Введите добавляемые элементы: ";
    for (int i = 0; i < k; i++)
        cin >> b[position - 1 + i];

    for (int i = position - 1; i < n; i++)
        b[i + k] = a[i];

    delete[] a;
    a = b;
    n += k;
    cout << "Результат: ";
    for (int i = 0; i < n; i++)
        cout << a[i] << ' ';
    cout << endl;

    delete[] a;
    return 0;
}