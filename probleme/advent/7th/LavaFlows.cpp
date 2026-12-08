#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
using namespace std;

ifstream in ("LavaFlows.in");
const int ISAT = 0;
const int ISFROM = 1;
const int ISBETWEEN = 2;

struct Coords {
    double x;
    double y;
};
bool operator!=(const Coords& a, const Coords& b) { return a.x != b.x || a.y != b.y; }

// o instructiune = o ecuatie; un nume poate aparea in mai multe instructiuni
struct Instruction {
    int type;
    string point;   // numele din stanga ("X is ...")
    string a, b;    // de cine depinde (from A / between A and B)
    Coords v;       // coordonata (at) sau offsetul (from)
};

unordered_map<string, Coords> location;   // DOAR pozitii reale, niciodata offseturi
bool conflict = false;

// pune pozitia lui id; intoarce true daca am aflat ceva nou
bool setLocation(const string& id, Coords c) {
    auto it = location.find(id);
    if (it != location.end()) {
        if (it->second != c) {
            cerr << "conflict la " << id << "\n";
            conflict = true;
        }
        return false;
    }
    location[id] = c;
    return true;
}

bool known(const string& id) { return location.count(id) > 0; }

int main() {
    vector<Instruction> instr;
    string codline;
    while (getline(in, codline)) {
        if (codline.empty()) continue;
        stringstream ss(codline);
        string id, skip, word;
        ss >> id >> skip >> word;
        Instruction ins;
        ins.point = id;
        char comma;
        if (word == "at") {
            // "A is at 10606,13707"
            ins.type = ISAT;
            ss >> ins.v.x >> comma >> ins.v.y;
        } else if (word == "between") {
            // "D is between E and B"
            ins.type = ISBETWEEN;
            string skipand;
            ss >> ins.a >> skipand >> ins.b;
        } else {
            // "B is +17,-161 from A"
            ins.type = ISFROM;
            stringstream nums(word);
            nums >> ins.v.x >> comma >> ins.v.y;
            string skipfrom;
            ss >> skipfrom >> ins.a;
        }
        instr.push_back(ins);
    }

    // repetam pana nu mai aflam nimic nou; fiecare ecuatie se poate folosi in ambele sensuri
    bool changed = true;
    while (changed) {
        changed = false;
        for (const Instruction& ins : instr) {
            const string& p = ins.point;
            if (ins.type == ISAT) {
                changed |= setLocation(p, ins.v);
            } else if (ins.type == ISFROM) {
                // p = a + v   <=>   a = p - v
                if (known(ins.a)) {
                    Coords c = location[ins.a];
                    changed |= setLocation(p, {c.x + ins.v.x, c.y + ins.v.y});
                }
                if (known(p)) {
                    Coords c = location[p];
                    changed |= setLocation(ins.a, {c.x - ins.v.x, c.y - ins.v.y});
                }
            } else {
                // p = (a + b) / 2   <=>   b = 2p - a   <=>   a = 2p - b
                if (known(ins.a) && known(ins.b)) {
                    Coords ca = location[ins.a], cb = location[ins.b];
                    changed |= setLocation(p, {(ca.x + cb.x) / 2, (ca.y + cb.y) / 2});
                }
                if (known(p) && known(ins.a)) {
                    Coords cp = location[p], ca = location[ins.a];
                    changed |= setLocation(ins.b, {2 * cp.x - ca.x, 2 * cp.y - ca.y});
                }
                if (known(p) && known(ins.b)) {
                    Coords cp = location[p], cb = location[ins.b];
                    changed |= setLocation(ins.a, {2 * cp.x - cb.x, 2 * cp.y - cb.y});
                }
            }
        }
    }

    for (string target : {"SHOVEL", "X"}) {
        if (known(target))
            cout << target << ": " << location[target].x << "," << location[target].y << "\n";
        else
            cout << target << ": nu se poate calcula din input\n";
    }
    if (conflict) cout << "(atentie: instructiuni contradictorii)\n";
    return 0;
}
