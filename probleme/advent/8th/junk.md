passstart += 100000000000000;
    password = skip1;
    cout << seed << endl;
    cout << passstart << endl;
    cout << passlenght << endl << endl;
        for (long long i = 1;(password.size() < minpasslenght+1); i++) {
            string temp = "\0";
            for (long long j = i; j <+ i + i; j++) {
                temp.push_back(password[j]);
            }
            reverseString(temp);
            password+=temp;
        }
    cout << password << endl;
    if (password == "Mabcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc") {
        cout << "DA";
    }
    else cout << "NU";
    cout << "\n\n\n"; 
    unsigned long long puta = passstart + passlenght;
    for (unsigned long long i = passstart; i < puta; i++) {
        cout << password[i];
    }