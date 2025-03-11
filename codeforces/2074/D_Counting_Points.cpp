#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> x(n), r(n);
    for(int i = 0; i < n; i++) cin >> x[i];
    for(int i = 0; i < n; i++) cin >> r[i];

    unordered_map<long long, int> mp; // mp[x] = max y

    for(int i = 0; i < n; i++) {
        int c = x[i];
        int rad = r[i];
        for(int j = c - rad; j <= c + rad; j++) {
            long long dx = abs(j - c);
            long long diff = 1LL * rad * rad - dx * dx;
            if (diff < 0) continue;
            int y_max = (int)floor(sqrt((long double) diff));
            if(mp.find(j) == mp.end()) {
                mp[j] = y_max;
            } else {
                mp[j] = max(mp[j], y_max);
            }
        }
    }

    long long answer = 0;
    for(auto p : mp) {
        answer += 2LL * p.second + 1;
    }
    cout << answer << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin >> t;
    while(t--) {
        solve();
    }

    return 0;
}