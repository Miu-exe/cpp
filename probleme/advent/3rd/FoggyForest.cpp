#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
using namespace std;
ifstream in ("FoggyForest.in");
//!!! boss cand cauti uramtoru copac de duci doar sa cresti j si nu mai mult daca nu gasesti si so gata matricea pacat
int howmanysquaresformposition(const bool* const* b, int j, int i, int n) {
    int sqr = 0;
    int dist = -1;
    for (int k = j+1; k < n; k++) {
        dist = 0;
        if (b[k][i]) {
            //cout << k << " //// ";
            dist = abs(k-j);
            if (dist != 0) {
                //cout << " dist: " << dist << "  ";
                if (b[k][i + dist]&&(i+dist) < n) {
                    if (b[j][i + dist]&&(i+dist) < n)
                        sqr++;
                }
            }    
        }
    }
    //cout << "functie -- i: " << i << "   j:" << j << "   dist: " << dist <<"     sqrt: "<< sqr << endl;
    return sqr;
}
bool tree_at(const bool* const* b, int x, int y, int n) {
    if (x < 0 || x >= n || y < 0 || y >= n) {
        return false;   // outside the matrix
    }
    return b[x][y];     // inside: true if tree, false if ground
}
int trees(const bool* const* b, int i, int j, int n) {
    int count = 0;
    for (int a = 1; a <= n - 1 - i; a++) {
    int maxc = min(i, n - 1 - j - a);
    for (int c = 0; c <= maxc; c++) {
        if (b[i + a][j + c] && b[i + a - c][j + c + a] && b[i - c][j + a])
            count++;
    }
}
    return count;
}
// pass a matrix as constant but readonly without knowing the size (const bool* const* matrix)
int main () {
    // read the first line
    string first;
    getline(in, first);

    // find n
    int n = 0;
    for (char c : first)
        if (c != ' ' && c != '\t' && c != '\r')
            n++;

    // make an n x n bool matrix
    bool** b = new bool*[n];
    for (int i = 0; i < n; i++)
        b[i] = new bool[n];

    // row 0 from the string
    int j = 0;
    for (char c : first)
        if (c != ' ' && c != '\t' && c != '\r')
            b[0][j++] = (c == '#');

    // rows 1 .. n-1 from the file
    char c;
    for (int i = 1; i < n; i++)
        for (int j = 0; j < n; j++) {
            in >> c;
            b[i][j] = (c == '#');
        }
    // usable matrix b[][], true if tree
    // n nr de coloane si lini de la 0 la n-1
    int partate = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (b[i][j]) {
                int x =trees(b,i,j,n);
                //cout << x << " ";
                partate += x;
            }
        }
    }
    cout << "\n "<< partate;

}