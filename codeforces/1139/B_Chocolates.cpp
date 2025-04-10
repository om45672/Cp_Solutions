#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    
    ll total = 0;
    int prev = INT_MAX; // Initialize with a large value
    
    // Process from right to left
    for (int i = n - 1; i >= 0; --i) {
        // Current can't be more than a[i] and must be less than prev
        int curr = min(a[i], prev - 1);
        // Ensure curr is non-negative
        curr = max(curr, 0);
        total += curr;
        prev = curr;
    }
    
    cout << total << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
    
    return 0;
}