#include <iostream>

using namespace std;

bool funk(long long n) {
    long long cnt=0;
    if (n%2==0) {
        cnt++;
        while (n%2==0) n/=2;
    }
    if (n%3==0) {
        cnt++;
        while (n%3==0) n/=3;
    }
    for (long long i=6; (i-1)*(i-1)<=n; i+=6) {
        if (n%(i-1)==0) {
            cnt++;
            if (cnt>2) return false;
            while (n%(i-1)==0) n/=(i-1);
        }
        if (n%(i+1)==0) {
            cnt++;
            if (cnt>2) return false;
            while (n%(i+1)==0) n/=(i+1);
        }
    }
    if (n>1) cnt++;
    return cnt==2;
}


int main() {
    long long n, cnt=0;
    cin >> n;
    for (long long i=5; i<=n; i++) {
        if (funk(i)) {
            //cout << i << '\n';
            cnt++;
        }
    }
    cout << cnt;


    return 0;
}