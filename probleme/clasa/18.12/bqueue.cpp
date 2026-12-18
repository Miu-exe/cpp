#include <deque>
#include <iostream>
#include <string>
using namespace std;

int main() {
    bool ok = true;
    string p;
    deque<char> d;
    cin >> p;
    for (char c : p) {
        d.push(c);
    }
   while (d.size() > 1) {
        if (d.front() != d.back()) {
            ok = false;
            break;
        }
        d.pop_front();
        d.pop_back();
    }
    if (ok) {
        cout << "da";
    }
    else {
        cout << "nu";
    }

}