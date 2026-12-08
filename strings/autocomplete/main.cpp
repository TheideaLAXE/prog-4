#include <iostream>

using namespace std;

const wchar_t BASECHAR = L'а';

struct Node {
    int f;
    bool last;
    wchar_t c;
    Node** p;

    Node(const wchar_t c) : c(c) {
        p = new Node*[31];
        for (int i=0; i<31; i++) {
            p[i] = nullptr;
        }
        last=false;
        f=-2;
        //-2, no info yet
        //-1, goes to multiple
        //0-31, index to only possible path
    }
    ~Node() {
        for (auto i=0; i<31; i++)
            delete p[i];
        delete[] p;
    }

    void add(const wchar_t c) {
        const int t=c-BASECHAR;
        if (!last && f!=-1) {
            for (int i=0; i<31; i++) {
                if (p[i]!=nullptr && t!=i) {
                    f=-1;
                    break;
                }
            }
        }
        if (p[t]==nullptr) {
            if (f==-2)
                f=t;
            p[t]=new Node(c);
        }
    }
};

void funk(Node* R, const wstring &s) {
    Node* curr = R;
    for (int i=0; i<s.size(); i++) {
        curr->add((s[i]));
        curr=curr->p[s[i]-BASECHAR];
    }
    curr->last=true;
    curr->f=-1;
}

void print(Node* R) {
    wchar_t c;
    Node* curr=R;
    while (true) {
        if (curr->f==-1) {
            wcout << curr->c;
            if (curr->last) {
                wcout << L"-\n";
            }
            bool has_next=false;
            for (int i=0; i<31; i++) {
                if (curr->p[i] != nullptr) {
                    has_next=true;
                    wchar_t x=BASECHAR+i;
                    wcout << L'-' << x << L'\n';
                }
            }
            if (!has_next) {
                wcout << L'\n';
                return;
            }
        }
        else { //only one path
            while (curr->f != -1) {
                if (curr != R) wcout << curr->c << L'\n';
                if (curr->last) {
                    curr->f = -1;
                    continue;
                }
                curr = curr->p[curr->f];
            }
            continue;
        }
        while (true) {
            wcin >> c;
            if (c==L'0')
                break;
            if (curr->p[c-BASECHAR]!=nullptr) {
                curr=curr->p[c-BASECHAR];
                break;
            }
        }
    }
}


int main() {
    locale loc("mk_MK.utf8");
    locale::global(loc);
    wchar_t c = BASECHAR;
    for (int i=0; i<70; i++) {
        wcout << c << L'\n';
        c+=1;
    }
    // ????? why does it skip letters?!

    Node R(L' ');
    while (true) {
        wcout << L"0: exit\n1: add word\n2: check word, char by char\n3: add n words\n\n";
        int t=0;
        wcin >> t;
        if (t==0) {
            break;
        }
        if (t==1) {
            wstring s;
            wcin >> s;
            funk(&R, s);
        }
        else if (t==2) {
            wcout << L"0: to stop\n";
            print(&R);
        }
        else if (t==3) {
            int n;
            wcin >> n;
            for (int i=0; i<n; i++) {
                wstring s;
                wcin >> s;
                funk(&R, s);
            }
        }
    }


    return 0;
}