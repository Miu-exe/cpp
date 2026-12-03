#include <fstream>
using namespace std;

bool isPalindrome(int arr[], int n) {
    int left = 0;
    int right = n - 1;

    while (left < right) {
        if (arr[left] != arr[right]) {
            return false; // Mismatch found
        }
        left++;
        right--;
    }
    return true; // All mirrored elements matched
}

void moveleft(int arr[], int n) {
    if (n <= 1) return;

    int temp = arr[0];
    for (int i = 0; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    arr[n - 1] = temp;
}

int main() {
    int n;
    int v[1001];
    ifstream in ("palindrom_ciclic.in");
    ofstream out ("palindrom_ciclic.out");
    in >> n;
    for (int i = 0; i < n; i++) {
        in >> v[i];
    }
    int permutari = 0;
    while (!isPalindrome(v,n) && permutari <= n) {
        permutari++;
        moveleft(v,n);
    }
    if (permutari > n) {
        out << "NU";
    }
    else {
        out << "DA " << permutari;
    }
}