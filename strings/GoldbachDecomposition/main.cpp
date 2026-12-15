#include <iostream>

using namespace std;

bool prim(long long x) {
    if (x<2) return 0;
    if (x==2 || x==3) return 1;
    if (x%2==0 || x%3==0) return 0;
    for (long long i=6; (i-1)*(i-1)<=x; i+=6) {
        if (x%(i-1)==0 || x%(i+1)==0) return 0;
    }
    return 1;
}

void funk(long long n) {
    if (prim(n-2)) {
        cout << n << " = 2 + " << (n-2) << '\n';
        return;
    }
    if (prim(n-3)) {
        cout << n << " = 3 + " << (n-3) << '\n';
        return;
    }
    for (long long i=6; i-1<=n/2; i+=6) {
        if (prim(i-1) && prim(n-i+1)) {
            cout << n << " = " << i-1 << " + " << (n-i+1) << '\n';
            return;
        }
        if (prim(i+1) && prim(n-i-1)) {
            cout << n << " = " << i+1 << " + " << (n-i-1) << '\n';
            return;
        }
    }
}

int main() {
    long long t, n;
    cin >> t;
    for (auto i=0; i<t; i++) {
        cin >> n;
        funk(n);
    }


    return 0;
}