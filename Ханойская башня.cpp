#include <iostream>
using namespace std;

int n = 5;
int st[3][5];
int cnt[3] = { 0, 0, 0 };

void print()
{
    cout << endl;
    for (int level = n - 1; level >= 0; level--)
    {
        for (int t = 0; t < 3; t++)
        {
            if (level < cnt[t])
            {
                int d = st[t][level];
                int stars = 2 * d - 1;
                int left = (2 * n - 1 - stars) / 2;
                for (int i = 0; i < left; i++)
                    cout << ' ';
                for (int i = 0; i < stars; i++)
                    cout << '*';
                for (int i = 0; i < left; i++)
                    cout << ' ';
            }
            else
            {
                for (int i = 0; i < 2 * n - 1; i++)
                    cout << ' ';
            }
            cout << "  ";
        }
        cout << endl;
    }
}

void move(int from, int to)
{
    int d = st[from][cnt[from] - 1];
    cnt[from]--;
    st[to][cnt[to]] = d;
    cnt[to]++;
    print();
}

void tower(int k, int from, int to, int aux)
{
    if (k == 0)
        return;

    tower(k - 1, from, aux, to);
    move(from, to);
    tower(k - 1, aux, to, from);
}

int main()
{
    for (int i = 0; i < n; i++)
    {
        st[0][i] = n - i;
    }
    cnt[0] = n;
    print();
    tower(n, 0, 2, 1);
    return 0;
}