#include <iostream>
#include <stack>
#include <string>
using namespace std;
int main () {
    string paranteze;
    cin >> paranteze;
    stack<char> s;
    for (char c : paranteze) {
        if (c == '(') {
            s.push(c);
        }
        if (c == ')') {
            if (s.empty()) {
                cout << "Nu";
                return 0;
            }
            s.pop();
        }

    }
    if (s.empty()) {
        cout << "da";
    }
    else cout << "nu";
return 0;
}