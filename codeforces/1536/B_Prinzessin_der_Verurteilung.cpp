#include <bits/stdc++.h>
using namespace std;

string get_label(int n) {
    string res;
    while (n >= 0) {
        res = char('a' + n % 26) + res;
        n = n / 26 - 1;
    }
    return res;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        int i = 0;
        while (s.find(get_label(i)) != string::npos) ++i;
        cout << get_label(i) << '\n';
    }
}
