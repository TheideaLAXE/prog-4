#include <iostream>

using namespace std;

const wchar_t BASECHAR = L'а';

wchar_t mkd(const int i) {
    if (i<=7)  return static_cast<wchar_t>(BASECHAR+i);
    if (i==8) return static_cast<wchar_t>(BASECHAR+8);
    if (i<=23) return static_cast<wchar_t>(BASECHAR+i+1);
    switch (i) {
        case 24: return L'ѓ';
        case 25: return L'ѕ';
        case 26: return L'ј';
        case 27: return L'љ';
        case 28: return L'њ';
        case 29: return L'ќ';
        case 30: return L'џ';
        default: return L'\0';
    }
}

int rmkd(const wchar_t c) {
    if (c>=L'а' && c<=L'з') return static_cast<int>(c-BASECHAR);
    if (c==L'и') return 8;
    if (c>=L'к' && c<=L'ш') return static_cast<int>(c-BASECHAR)-1;

    if (c==L'ѓ') return 24;
    if (c==L'ѕ') return 25;
    if (c==L'ј') return 26;
    if (c==L'љ') return 27;
    if (c== L'њ') return 28;
    if (c==L'ќ') return 29;
    if (c==L'џ') return 30;

    return 31;
}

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
        const int t=rmkd(c);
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
            p[t]=new Node(mkd(t));
        }
    }
};

void funk(Node* R, const wstring &s) {
    Node* curr=R;
    for (int i=0; i<s.size(); i++) {
        const int idx=rmkd(s[i]);
        curr->add(s[i]);
        curr=curr->p[idx];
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
                if (curr->p[i]!=nullptr) {
                    has_next=true;
                    wchar_t x=mkd(i);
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
            if (c==L'\n')
                break;
            const int idx=rmkd(c);
            if (idx>=0 && idx<31 && curr->p[idx]!=nullptr) {
                curr=curr->p[idx];
                break;
            }
        }
    }
}


int main() {
    locale loc("mk_MK.utf8");
    locale::global(loc);
    // wcout << L'ј'-L'а';
    // wchar_t c = BASECHAR;
    // for (int i=0; i<70; i++) {
    //     wcout << i << " " << c << L'\n';
    //     c+=1;
    // }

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

/*
0 а
1 б
2 в
3 г
4 д
5 е
6 ж
7 з
8 и
10 к
11 л
12 м
13 н
14 о
15 п
16 р
17 с
18 т
19 у
20 ф
21 х
22 ц
23 ч
24 ш

35 ѓ
37 ѕ
40 ј
41 љ
42 њ
44 ќ
47 џ
 */