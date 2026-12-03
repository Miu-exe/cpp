#include <iostream>
using namespace std;

bool prime[1001];
bool inY[1001];   // inY[p] = true -> p is in sequence Y

void sieveOfEratosthenes(bool prime[], int n) {
    for (int i = 2; i <= n; ++i)
        prime[i] = true;
    if (n >= 0) prime[0] = false;
    if (n >= 1) prime[1] = false;

    for (long long i = 2; i * i <= n; ++i)
        if (prime[i])
            for (long long j = i * i; j <= n; j += i)
                prime[j] = false;
}

int main() {
    int n;
    int X[501];
    cin >> n;
    int mx = 1;
    for (int i = 0; i < n; i++) {
        cin >> X[i];
        if (X[i] > mx)
            mx = X[i];
    }
    sieveOfEratosthenes(prime, mx);

    for (int i = 0; i < n; i++) {
        int x = X[i];
        // x gets smaller each time we divide, so the loop stops early
        for (int p = 2; p <= x; p++) {
            if (prime[p] && x % p == 0) {
                int e = 0;               // exponent of p
                while (x % p == 0) {
                    x /= p;
                    e++;
                }
                if (e == 1)
                    inY[p] = true;
            }
        }
    }

    bool empty = true;
    for (int p = 2; p <= mx; p++) {
        if (inY[p]) {
            cout << p << ' ';
            empty = false;
        }
    }
    if (empty)
        cout << "Sirul Y este vid.";

    return 0;
}