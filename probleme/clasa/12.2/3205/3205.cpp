#include <fstream>
using namespace std;
ifstream fin("calcfunct.in");
ofstream fout("calcfunct.out");
int pozMax(int a[1001], int x) {
    int max = -99999999;
    int maxpos = 1;
    for (int i = 1; i <= x; i++) {
        if (max < a[i]) {
            max = a[i];
            maxpos = i;
        }
    }
    return maxpos;
}
void pozMin(int a[1001], int x, int &p) {
    p = 1;
    for (int i = 1; i <= x; i++) {
        if (a[i] < a[p])
            p = i;
    }
}

void schimb(int &a, int &b) {
    int temp = a;
    a = b;
    b= temp;
}

void afisare(int v[], int pozInit, int pozFin)
{
    for (int i = pozFin; i >= pozInit; i--)
        fout << v[i] << ' ';
}
int main()
{
    int n, v[101];
    fin >> n;
    for (int i = 1; i <= n; i++)
        fin >> v[i];

    int pmax = pozMax(v, n);
    int pmin;
    pozMin(v, n, pmin);

    if (pmin > pmax)
        schimb(pmin, pmax);

    afisare(v, pmin, pmax);
    return 0;
}