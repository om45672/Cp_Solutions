#include <bits/stdc++.h>
using namespace std;

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(2 * n);
        
        for (int i = 0; i < 2 * n; i++) {
            cin >> a[i];
        }
        
        // Sort the skill levels
        sort(a.begin(), a.end());
        
        // Compute the minimum possible absolute difference
        cout << a[n] - a[n - 1] << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    solve();
    return 0;
}
