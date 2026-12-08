#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
using namespace std;
ifstream in ("ObscuredAirfield.in");

unordered_map<int, vector<int>> adj; 
unordered_set<int> used;
int pickNext(int id, int maxDeg) {// finds the id of the next good neibord cu maxdeg vecini
    for (int nb : adj[id]) {
        if (used.count(nb) == 0 && (int)adj[nb].size() <= maxDeg)
            return nb;
    }
    return -1;
}
pair<int, int> findPos(const vector<vector<int>>& airfield, int N, int id) {// find fos of id
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++)
            if (airfield[i][j] == id)
                return {i, j};
    return {-1, -1};
}
// applies transformation number k (0..7) to the vector (a, b)
pair<int, int> transform(int k, pair<int, int> v) {
    int a = v.first, b = v.second;
    switch (k) {
        case 0: return { a,  b};   // no change
        case 1: return { b, -a};   // rotate 90
        case 2: return {-a, -b};   // rotate 180
        case 3: return {-b,  a};   // rotate 270
        case 4: return { a, -b};   // mirror
        case 5: return {-b, -a};   // mirror + rotate 90
        case 6: return {-a,  b};   // mirror + rotate 180
        case 7: return { b,  a};   // mirror + rotate 270
    }
    return {0, 0};
}
int main () {
    string line;
    while(getline(in,line)) {
        if (line.empty()) continue; 
        stringstream ss(line);
        int key;
        char sep;
        ss >> key >> sep;
        vector<int> values;
        int x;
        while (ss >> x) {
            adj[key].push_back(x);
            adj[x].push_back(key);
            ss >> sep;
        }

    }
    //test//
    cout << "lights: " << adj.size() << "\n";
    for (auto &[id, nb] : adj)
        if (nb.size() == 2) cout << "corner: " << id << "\n";
    //test//

    int N = 41; // matsize
    vector<vector<int>> airfield(N + 1, vector<int>(N + 1));
    // gasim primu colt
    int corner = -1;
    for (auto &[id, nb] : adj)
        if (nb.size() == 2)// cand gaseste primu id cu 2 noduri il face corner
            { corner = id; break; }
    // il facem ineceput
    airfield[1][1] = corner;
    used.insert(corner);//si il bagam in used;
    for (int j = 2; j <= N; j++) {
        int next = pickNext(airfield[1][j - 1], 3);
        airfield[1][j] = next;
        used.insert(next);
    }
    for (int i = 2; i <= N;i++) {
        for (int j = 1; j <= N;j++) {
                int next = pickNext(airfield[i-1][j], 4);
                airfield[i][j] = next;
                used.insert(next);
        }
    }
    cout << airfield[21][21] << endl;
    pair<int, int> p1 = findPos(airfield, N, 1);
    pair<int, int> p2 = findPos(airfield, N, 2);
    pair<int, int> p3 = findPos(airfield, N, 3);
    pair<int, int> pT = findPos(airfield, N, 2026); 
    // target coordinates from the puzzle
    pair<int, int> t1 = {47, 30};
    pair<int, int> t2 = {29, 59};
    pair<int, int> t3 = {56, 35};

// target vectors
    pair<int, int> t12 = {t2.first - t1.first, t2.second - t1.second};   // 1 -> 2
    pair<int, int> t13 = {t3.first - t1.first, t3.second - t1.second};   // 1 -> 3

// your grid vectors (p1, p2, p3 come from Step A)
    pair<int, int> g12 = {p2.first - p1.first, p2.second - p1.second};   // 1 -> 2
    pair<int, int> g13 = {p3.first - p1.first, p3.second - p1.second};   // 1 -> 3
    int K = -1;
    for (int k = 0; k < 8; k++) {
        if (transform(k, g12) == t12 && transform(k, g13) == t13) {
            K = k;
            break;
        }
    }
    cout << "transformation: " << K << "\n";
    pair<int, int> r1 = transform(K, p1);   // light 1 after the transformation
    
    pair<int, int> offset = {t1.first - r1.first, t1.second - r1.second};
    pair<int, int> rT = transform(K, pT);   // pT is from Step A
    int x = rT.first + offset.first;
    int y = rT.second + offset.second;
    cout << x << "," << y << "\n";
    return 0;
}
