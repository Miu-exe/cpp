#include <iostream>
#include <fstream>
#include <string>
using namespace std;

ifstream in ("WordPass.in");


void reverseString(std::string& s) {
    long long left = 0;
    long long right = s.length() - 1;

    while (left < right) {
        char temp = s[left];
        s[left] = s[right];
        s[right] = temp;
        
        left++;
        right--;
    }
}
int main() {
    string skip;
    string seed;
    long long passstart, passlenght;
    in >> skip >> seed >> skip >> skip >> passstart >> skip >> skip >> passlenght;
    long long minpasslenght = passstart + passlenght;
    string password = seed;
    string temp;
    string skip1 = "M" + password;
    string seedg = skip1;
    passstart +=100000000000000;
    int originlenght = seedg.size();
    for (long long passprinstring = passstart; passprinstring < passlenght + passstart; passprinstring++) {
        long long int pos = passprinstring;
        while (pos >= originlenght) {
            long long i;
            for (i = 0; originlenght + i * (i - 1) / 2 <= pos; i++);
            i--;
            //pos = originlenght + i * (i - 1) / 2;
            long long k  = pos - (originlenght + i * (i - 1) / 2);
            pos = (2*i-1-k); // (2i - 1 - k)
        }
        cout << seedg[pos];
    }
    cout << endl;
    return 0;
}