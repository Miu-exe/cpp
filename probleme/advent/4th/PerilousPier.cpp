#include <iostream>
#include <fstream>
#include <string>
using namespace std;
ifstream in ("PerilousPier.in");


bool isPartialRepeatedPattern(const string& pattern, const string& target) {
    if (pattern.empty()) return target.empty();
    for (size_t i = 0; i < target.length(); ++i) {
        if (target[i] != '?' && target[i] != pattern[i % pattern.length()]) {
            return false;
        }
    }

    return true;
}
bool allSameChar(const string& s) {
    for (size_t i = 1; i < s.size(); ++i) {
        if (s[i] != s[0]) return false;
    }
    return true;
}
int howmanyopspercode(string code) {
    if (allSameChar(code)) return 1;
    int n = code.length();
    for (int p = 1; p <=n; p++ ) {
        string inq(p,'?');
        for (int i = 0; i < n; i++) {
            if (code[i]!='?')
            inq[i%p] = code[i];
        }
        cout << inq << endl;
        if (isPartialRepeatedPattern(inq,code)) {
            return p;
        }

    }
    return n;

}
int main () {
    string word;
    int cnt = 0;
    string longstring;
    while(getline(in,word)) {
        longstring += word;
    }
    cout << howmanyopspercode(longstring);
}