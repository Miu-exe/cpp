#include <iostream>
#include <string>
#include <queue>
using namespace std;
int main() {
    int x,n;
    queue<int> q;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >>x;
        q.push(x);
    }
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
}