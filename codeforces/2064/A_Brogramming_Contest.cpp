#include <bits/stdc++.h>

using namespace std;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        string s;
        cin >> s;
        int i = 0;
        int ans = 0;
        if (s[0] == '1') {
            for (i = 1; i < n; i++) {
                if (s[i] == '0') break;
            }
            s.erase(0, i);
            if (s.length() == 0) {
                cout << 1 << endl;
                continue;
            }
            ans += 2;
        }
        n = s.length();
        int edge01 = s[n - 1] == '0' ? 0 : 1;
        int mid01 = 0;
        bool f0 = false, one = false, l0 = false;
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') {
                f0 = true;
            }
            if (f0 && s[i] == '1') one = true;
            if (f0 && one && s[i] == '0') l0 = true;
            if (f0 && one && l0) {
                mid01++;
                one = false;
                l0 = false;
            }
        }
        ans += (edge01 + (2 * mid01));
        cout << ans << endl;

    }
    return 0;
}