#include <bits/stdc++.h>
using namespace std;

vector<char> get_options(char c) {
    vector<char> res;
    if (c == 'a') {
        res.push_back('b');
    } else if (c == 'z') {
        res.push_back('y');
    } else {
        res.push_back(c - 1);
        res.push_back(c + 1);
    }
    return res;
}

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;
    for (int i = 0; i < n / 2; ++i) {
        int j = n - i - 1;
        char c1 = s[i], c2 = s[j];
        vector<char> opts1 = get_options(c1);
        vector<char> opts2 = get_options(c2);
        bool found = false;
        for (char o1 : opts1) {
            for (char o2 : opts2) {
                if (o1 == o2) {
                    found = true;
                    break;
                }
            }
            if (found) break;
        }
        if (!found) {
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}