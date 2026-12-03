#include <iostream>
using namespace std;

int nr_sa(int a[][100], int n, int m)
{
    int cnt = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
        {
            bool minLin = true, maxLin = true;
            for (int k = 0; k < m; k++)
            {
                if (a[i][k] < a[i][j]) minLin = false;
                if (a[i][k] > a[i][j]) maxLin = false;
            }
            bool minCol = true, maxCol = true;
            for (int k = 0; k < n; k++)
            {
                if (a[k][j] < a[i][j]) minCol = false;
                if (a[k][j] > a[i][j]) maxCol = false;
            }
            if ((minLin && maxCol) || (maxLin && minCol))
                cnt++;
        }
    return cnt;
}

int main()
{
    int a[100][100] = {{5, 2, 8, 4, 9, 3},
                       {7, 1, 6, 3, 8, 5}};
    cout << nr_sa(a, 2, 6); // trebuie sa afiseze 2
    return 0;
}
