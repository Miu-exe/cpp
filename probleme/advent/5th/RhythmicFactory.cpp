#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <set>
using namespace std;
ifstream in ("RhythmicFactory.in");

const int APPEND  = 0;   // [A]
const int MULT    = 1;   // [*A]
const int DIV     = 2;   // [/A]
const int REPLACE = 3;   // [A->B]
const int OCT     = 4;   // [oct]
const int BKSP    = 5;   // [bksp]
struct Button {
    int type;
    long long a;
    long long b;
};
int countDigits(long long n) {
    return to_string(abs(n)).length();
}
long long applyButton(const Button& btn, long long n) {
    long long oldn= n;
    switch (btn.type) {
        case APPEND: {
            if (n == 0) {
                n = btn.a;
            }
            else {
                long long p = 1;
                for (int i = 0; i < countDigits(btn.a); i++) p *= 10;
                n*=p;
                n+= btn.a;
            }
            break;
        }
        case MULT: {   
            n*=btn.a;
            break;
        }
        case DIV: {
            n/=btn.a;
            break;
        }
        case REPLACE: {
            string temp = to_string(n);
            string sa = to_string(btn.a);
            string sb = to_string(btn.b);
            size_t pos = 0;
            while ((pos = temp.find(sa, pos)) != string::npos) {
                temp.replace(pos, sa.length(), sb);
                pos += sb.length();
                }
            n = stoll(temp);
            break;
        }
        case OCT: {
            long long octal = 0, place = 1;
            while (n > 0) {
                int remainder = n % 8;
                octal += remainder * place;
                n /= 8;
                place *= 10;
            }
            n = octal;
            break;
        }
        case BKSP: {    
            n/=10;
            break;
        }
    }
    if (n > 9999) {
        n=oldn;
    }
    return n;
}
int main () {
    vector<Button> buttons;
    string cod;
    while(in >> cod) {
        cod.erase(remove(cod.begin(), cod.end(), '['), cod.end());
        cod.erase(remove(cod.begin(), cod.end(), ']'), cod.end());
        // strip form []
        if (cod.find("bksp") != string::npos) {
            buttons.push_back({BKSP, 0, 0});
        }
        else if (cod.find("oct") != string::npos) {
            buttons.push_back({OCT, 0, 0});
        }
        else if (cod.find("->") != string::npos) {
            int poz = cod.find("->");
            int a = stoi(cod.substr(0, poz));
            int b = stoi(cod.substr(poz+2));
            buttons.push_back({REPLACE,a, b});
        }
        else if (cod.find("*") != string::npos) {
            int x = stoi(cod.substr(1)); 
            buttons.push_back({MULT, x, 0});
        }
        else if (cod.find("/") != string::npos) {
            int x = stoi(cod.substr(1)); 
            buttons.push_back({DIV, x, 0});
        }
        else {
            int x = stoi(cod);
            buttons.push_back({APPEND, x, 0});
        }
    }
    sort(buttons.begin(), buttons.end(), [](const Button& x, const Button& y) {
        return x.type < y.type;
    });
    // de aci solve
    set<long long> seen;
    seen.insert(0);
    vector<long long> frontier;
    frontier.push_back(0);
    for (int step = 1; step <= 100; step++) {
        vector<long long> next;
        for (long long valude : frontier) {
            for (const Button& btn : buttons) {
                long long x;
                x= applyButton(btn,valude);
                if (seen.insert(x).second) {
                    next.push_back(x);
                }
            }
        }
        frontier = next;
    }
    long long sum = 0;
    for (long long value : seen) {
        sum += value;
    }
    cout << "\n" << sum << endl;
    
    
    
    
    return 0;
}