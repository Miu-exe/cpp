int summat(int a[][100], int &n) {
    int s = 0;
    for (int i = 0 ; i < n; i++) {
        s+= a[i][i];
    }
    return s;
}
int summatsecunt(int a[][100], int &n) {
    int s = 0;
    for (int i = 0 ; i < n; i++) {
        
    }
    return s;
}
int summatsecunt(int a[][100], int &n) {
    int s = 0;
    for (int i = 0 ; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i+j > n+1)
            s+= a[i][n-1-i];
        }
    }
    return s;
}
bool isPrime(long long n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }

    return true;
}
void ismatprim(int a[][100], int &n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << isPrime(a[i][j]) << " ";
        }
    }
}
int nr_sa(int a[][100], int n, int m)
{
    int cnt = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)int FMBSorted(int a[2001][2001], int n)
{
    int j = n;
    // vrem linia in care 1 se afla cel mai in stanga adica unde j ii max
    for (int i = 1; i <= n && j >= 1; i++)
        while (j >= 1 && a[i][j] == 1)
            j--;
    // foru gaseste j max si dupa returrneaza linia
    
    return n - j;
}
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
        }12
    return cnt;
}
int FMBSorted(int a[2001][2001], int n)
{
    int j = n;
    // vrem linia in care 1 se afla cel mai in stanga adica unde j ii max
    for (int i = 1; i <= n && j >= 1; i++)
        while (j >= 1 && a[i][j] == 1)
            j--;
    // foru gaseste j max si dupa returrneaza linia

    return n - j;
}