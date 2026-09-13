#include <bits/stdc++.h>
#include <iostream>
using namespace std;
#define int long long

__int128 check(int ele, int freq) {
    if(ele == 0) {
        if(freq == 0) return -1;
        else {
            __int128 ans = 1;
            for(int i = 0; i <= freq; i++) ans = ans * 10;
            return ans - 1;
        }
    } else {
        __int128 ans = ele;
        for(int i = 1; i <= freq; i++) ans = ans * 10 + ele;
        return ans - 1;
    }
}

void print(__int128 x) {
    if(x == 0) {
        cout << 0;
        return;
    }

    if(x < 0) {
        cout << '-';
        x = -x;
    }

    string s;
    while(x > 0) {
        s += char('0' + x % 10);
        x /= 10;
    }

    reverse(s.begin(), s.end());
    cout << s;
}

void solve() {
    vector<int> freq(10);

    for(int i = 0; i <= 9; i++) {
        cin >> freq[i];
    }

    __int128 mini = check(1, freq[1]);

    if(freq[0] < 18)
        mini = min(mini, check(0, freq[0]));

    for(int i = 2; i <= 9; i++)
        mini = min(mini, check(i, freq[i]));

    print(mini);
    cout << endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1;
    cin >> T;

    while(T--) {
        solve();
    }

    return 0;
}