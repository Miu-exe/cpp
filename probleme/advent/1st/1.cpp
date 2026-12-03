#include <fstream>
#include <iostream>
using namespace std;
ifstream in ("dustyshead.in");
ofstream out ("dustyshead.out");

int main() {
    int v[1001] = {0};
    int n;
    while (in >> n) {
        v[n]++;
    }
    v[1001] = 1000000;
    int first, second, third;
    first = second = third = 1001;
    for (int i= 0; i <= 1000; i++) {
        if (v[i] != 0) {
            if (v[i] < v[first]) {
                third = second;
                second = first;
                first = i;
            } else if (v[i] < v[second]) {
                third = second;
                second = i;
            } else if (v[i] < v[third]) {
                third = i;
            }
        }
    }
    cout << first << " " << second << " " << third << endl;
    cout << (first*second*third);
}
// int main() {
//     int v[1001] = {0};
//     int n;
//     while (in >> n) {
//         v[n]++;
//     }
//     int first, second, third;
//     first = second = third = 1000;
//     for (int i= 0; i <= 1000; i++) {
//         if (v[i] > v[first]) {
//             third = second;
//             second = first;
//             first = i;
//         } else if (v[i] > v[second]) {
//             third = second;
//             second = i;
//         } else if (v[i] > v[third]) {
//             third = i;
//         }
//     }
//     cout << first << " " << second << " " << third << endl;
//     cout << (first*second*third);
// }