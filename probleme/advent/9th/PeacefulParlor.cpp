#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;
ifstream in ("PeacefulParlor.in");
// pt fiecare directie 3 stateuri:
// 0 = trebuie pus, 1 = nu pot pune, 2 = poate
struct cell{
    int up = 1, down = 1, left = 1, right = 1;
    char ch = '#';
};
 
void setlimits(vector<vector<cell>> &david) {
    int rows = david.size();
    for (int i = 0; i < rows; i++) {
        int cols = david[i].size();
        for (int j = 0; j < cols; j++) {
            if (i == 0) {
                david[i][j].up = 1;
            }
            if (j == 0) {
                david[i][j].left = 1;
            }
            if (i == rows - 1) {
                david[i][j].down = 1;
            }
            if (j == cols - 1) {
                david[i][j].right = 1;
            }
            // vecinul de sus: se conecteaza in jos?
            if (i > 0) {
                char v = david[i - 1][j].ch;
                if (v == '|' || v == 'F' || v == '7') {
                    david[i][j].up = 0;
                }
                else if (v == '-' || v == 'L' || v == 'J' || v == '#') {
                    david[i][j].up = 1;
                }
                else {
                    david[i][j].up = 2;
                }
            }
            // vecinul de jos: se conecteaza in sus?
            if (i < rows - 1) {
                char v = david[i + 1][j].ch;
                if (v == '|' || v == 'L' || v == 'J') {
                    david[i][j].down = 0;
                }
                else if (v == '-' || v == 'F' || v == '7' || v == '#') {
                    david[i][j].down = 1;
                }
                else {
                    david[i][j].down = 2;
                }
            }
            // vecinul din stanga: se conecteaza la dreapta?
            if (j > 0) {
                char v = david[i][j - 1].ch;
                if (v == '-' || v == 'F' || v == 'L') {
                    david[i][j].left = 0;
                }
                else if (v == '|' || v == '7' || v == 'J' || v == '#') {
                    david[i][j].left = 1;
                }
                else {
                    david[i][j].left = 2;
                }
            }
            // vecinul din dreapta: se conecteaza la stanga?
            if (j < cols - 1) {
                char v = david[i][j + 1].ch;
                if (v == '-' || v == '7' || v == 'J') {
                    david[i][j].right = 0;
                }
                else if (v == '|' || v == 'F' || v == 'L' || v == '#') {
                    david[i][j].right = 1;
                }
                else {
                    david[i][j].right = 2;
                }
            }
        }
    }
}
 
struct shape {
    char ch;
    bool up, down, left, right;
};
 
shape shapes[6] = {
    {'|', true,  true,  false, false},
    {'-', false, false, true,  true },
    {'F', false, true,  false, true },
    {'7', false, true,  true,  false},
    {'L', true,  false, false, true },
    {'J', true,  false, true,  false}
};
 
// 0 = trebuie pus, 1 = nu pot pune, 2 = poate
bool ok(int state, bool goes) {
    if (state == 0 && !goes) return false;
    if (state == 1 && goes) return false;
    return true;
}
 
int di[4] = {-1, 1, 0, 0};   // 0 = sus, 1 = jos, 2 = stanga, 3 = dreapta
int dj[4] = {0, 0, -1, 1};
int opus[4] = {1, 0, 3, 2};  // directia opusa
 
bool goesdir(const shape &s, int d) {
    if (d == 0) return s.up;
    if (d == 1) return s.down;
    if (d == 2) return s.left;
    return s.right;
}
 
shape findshape(char ch) {
    for (int k = 0; k < 6; k++) {
        if (shapes[k].ch == ch) return shapes[k];
    }
    return shapes[0]; // nu ar trebui sa ajunga aici
}
 
// Casuta (i, j) este '.'. Daca ii pun o forma cu directiile d1 si d2,
// se inchide o bucla mica (care nu contine toate traseele)?
bool smallloop(vector<vector<cell>> &david, int i, int j, int d1, int d2, int total) {
    int rows = david.size();
    int cols = david[0].size();
    int ti = i + di[d2], tj = j + dj[d2];   // al doilea vecin = tinta
    int ci = i + di[d1], cj = j + dj[d1];   // pornesc de la primul vecin
    int from = opus[d1];                    // directia din care am venit
    int len = 1;                            // casuta (i, j) insasi
    while (true) {
        if (ci < 0 || ci >= rows || cj < 0 || cj >= cols) return false;
        char ch = david[ci][cj].ch;
        if (ch == '#') return false;
        len++;
        if (ci == ti && cj == tj) {
            return len != total;    // bucla mare e ok, bucla mica nu
        }
        if (len > total) return false;  // siguranta
        int next = -1;
        if (ch == '.') {
            // casuta goala: drumul continua doar daca un traseu
            // vecin intra sigur in ea (starea 0)
            const cell &c = david[ci][cj];
            int st[4] = {c.up, c.down, c.left, c.right};
            for (int d = 0; d < 4; d++) {
                if (d != from && st[d] == 0) next = d;
            }
            if (next == -1) return false;   // drum deschis
        }
        else {
            shape s = findshape(ch);
            for (int d = 0; d < 4; d++) {
                if (goesdir(s, d) && d != from) next = d;
            }
        }
        ci += di[next];
        cj += dj[next];
        from = opus[next];
    }
}
 
char whatcangohere(vector<vector<cell>> &david, int i, int j, int total) {
    const cell &c = david[i][j];
    int count = 0;
    char found = '.';
    for (int k = 0; k < 6; k++) {
        const shape &s = shapes[k];
        if (!(ok(c.up, s.up) && ok(c.down, s.down) &&
              ok(c.left, s.left) && ok(c.right, s.right))) {
            continue;
        }
        // cele 2 directii ale formei
        int d1 = -1, d2 = -1;
        for (int d = 0; d < 4; d++) {
            if (goesdir(s, d)) {
                if (d1 == -1) d1 = d;
                else d2 = d;
            }
        }
        if (smallloop(david, i, j, d1, d2, total)) continue;
        count++;
        found = s.ch;
    }
    if (count == 1) return found;
    return '.';
}
 
int main() {
    string line;
    vector<vector<cell>> david;
    while (getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        david.push_back({});
        for (int i = 0; i < (int)line.size(); i++) {
            cell c;
            c.ch = line[i];
            david.back().push_back(c);
        }
    }
 
    // cate casute nu sunt '#'
    int total = 0;
    for (int i = 0; i < (int)david.size(); i++) {
        for (int j = 0; j < (int)david[i].size(); j++) {
            if (david[i][j].ch != '#') total++;
        }
    }
 
    int newthings = 1;
    while (newthings != 0) {
        newthings = 0;
        setlimits(david);
        for (int i = 0; i < (int)david.size(); i++) {
            for (int j = 0; j < (int)david[i].size(); j++) {
                if (david[i][j].ch == '.') {
                    char s = whatcangohere(david, i, j, total);
                    if (s != '.') {
                        david[i][j].ch = s;
                        newthings++;
                    }
                }
            }
        }
    }
 
    // verificare: au ramas casute nededuse?
    int ramase = 0;
    for (int i = 0; i < (int)david.size(); i++) {
        for (int j = 0; j < (int)david[i].size(); j++) {
            if (david[i][j].ch == '.') ramase++;
        }
    }
    if (ramase > 0) {
        cout << "Au ramas " << ramase << " casute '.'\n";
    }
 
     int n = david.size();     unsigned long long score = 0;     for  (int i = 0; i < n; i++) {         for (int j = 0; j < n; j++) {             long scorepercell = 0;             long multiplier = (1 + i) + (1000 * j);             switch(david[i][j].ch) {                 case '|':                     scorepercell = 2;                     break;                 case '-':                     scorepercell = 3;                     break;                 case 'F':                     scorepercell = 5;                     break;                 case '7':                     scorepercell = 7;                     break;                 case 'L':                     scorepercell = 11;                     break;                 case 'J':                     scorepercell = 13;                     break;             }             scorepercell = scorepercell * multiplier;             score += scorepercell;         }     }     cout << score;
}
 