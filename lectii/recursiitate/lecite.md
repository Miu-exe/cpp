recursivitate
- o funcite ce se apeleaza pe ea insasi
ex factorialul unui nr

long long fact(int n) {
    if (n == 0) {
        return 1;
    }
    return n*fact(n-1);
}
int s(int n) {
    if (n == 0) return 0;
    return n+s(s-1);
}
int putere(int a, int n) 
if (a == 0) {
    return 1;
return a*putere(a,n-1);
}