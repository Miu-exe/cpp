#include <iostream>
#include <fstream>
#include <string>
using namespace std;
ifstream in("FulminatingFarmland.in");
int dist(char a, char b) {
    int asch[128];
    for (int i = 0; i < 128; i++) {
        asch[i] = 0;
    }
    asch['r'] = 0;
    asch['o'] = 1;
    asch['y'] = 2;
    asch['g'] = 3;
    asch['b'] = 4;
    asch['v'] = 5;
    asch['\n'] = 0;
    int dista = asch[b] - asch[a];
    if (dista <= 0) dista += 6;
    return dista;
}
//char order[] = "roygbv";
//char ch;
//(strchr(ch, order) - order) = numaru ala
string celmailung(string original) {
    string final;
    int asch[128] = {};
    int n = original.length();
    for (int i = 0; i < n; i++) {
        asch[original[i]]++;
    }
    for (int i = 0; i < n; i++) {
        if (asch['r'] > 0) {
            final += 'r';
            asch['r']--;
        }
        else if (asch['v'] > 0) {
            final += 'v';
            asch['v']--;
        }
        else if (asch['b'] > 0) {
            final += 'b';
            asch['b']--;
        }
        else if (asch['g'] > 0) {
            final += 'g';
            asch['g']--;
        }
        else if (asch['y'] > 0) {
            final += 'y';
            asch['y']--;
        }
        else if (asch['o'] > 0) {
            final += 'o';
            asch['o']--;
        }
        else {
            break;
        }
    }
    return final;
}
int main() {
    string path;
    getline(in,path);
    int n;
    int distanta = 0;
    path = celmailung(path);
    n = path.length();
    cout << n << endl;
    char old = 'r';
    char current = 'r';
    for (int i = 0; i < n; ++i) {
        current = path[i];
        distanta += dist(old,current);
        old = current;
    }
    cout << distanta;

}