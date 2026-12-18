#include <stack>
#include <string>
#include <iostream>
using namespace std;
// stack<int> s;
// //operation 
int main() {
// s.push(50);// addds on top
// s.pop(); //eleimina last value
// int x = s.top(); // elementul din varf
// s.empty(); // bool gol sau nu?
// s.size(); // cate elemene

//ex

//inversul unui numar
string cuvant;
cin >> cuvant;
stack<char> s;
for (char c : cuvant) {
    s.push(c);
}
while (!s.empty()) {
    cout << s.top();
    s.pop();
}
}