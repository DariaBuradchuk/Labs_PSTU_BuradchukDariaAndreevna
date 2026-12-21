// 1
#include <iostream>
using namespace std;
int main() {
    int* n = new int; cin >> *n;
    int* m = new int[*n];
    for (int i = 0; i < *n; ++i) cin >> m[i];
    for (int i = 0; i < *n; ++i) {
        if (m[i] % 2 == 0) {
            if (i == 0 || i == *n - 1) m[i] = 0;
            else m[i] = m[i - 1] + m[i + 1];
        }
    }
    for (int i = 0; i < *n; ++i) cout << m[i] << " ";
    delete m; delete n;
    m = nullptr;
    return 0;
}

// 2
#include <iostream>
using namespace std;
int main() {
    int* n = new int; cin >> *n;
    int* m = new int[*n];
    for (int i = 0; i < *n; ++i) {
        m[i] = rand() % 100 + 1;
        cout << m[i] << " ";
    }
    int* sum = new int; *sum = 0;
    for (int i = 0; i < *n; ++i) *sum += m[i];
    cout << endl << *sum;
    delete sum; delete n; delete m;
    return 0;
}


// 3
#include <iostream>
using namespace std;
int main() {
    int n; cin >> n;
    //int a[n]; - ошибка (требуется константа) - статический массив
    int* m = new int[n]; // динамический массив

    //Пусть статический массив состоит из 5 элементов
    int a[5];
    //Пробуем внести меньше/больше элементов в a и m
    //for(int i = 0; i < 7 ++i) cin >> a[i]; - ошибка выход за граниы
    for (int i = 0; i < 3; ++i) cin >> a[i]; // 3 элемента запишутся - остальные нули
    // Введём больше меньше элементов в массив m
    for (int i = 0; i < n + 3; ++i) cin >> m[i];// нет ошибки, мы просто уходим в свободную оперативную память
    for (int i = 0; i < n + 3; ++i) cout << m[i] << " ";// либо выведится как введено, либо мусорное значение
    cout << endl;

    for (int i = 0; i < n - 3; ++i) cin >> m[i];//ошибки нет, всё нормально
    for (int i = 0; i < n; ++i) cout << m[i] << " ";//выведится часть массива и мусор
    cout << endl;

    delete m;
    return 0;
}