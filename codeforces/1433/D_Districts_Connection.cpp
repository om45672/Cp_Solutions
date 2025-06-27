#include <bits/stdc++.h>
using namespace std;
#define fastio() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define yes cout << "YES\n"
#define no cout << "NO\n"

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto &x : a) cin >> x;

    // Find first index with different gang from a[0]
    int diff_index = -1;
    for (int i = 1; i < n; ++i) {
        if (a[i] != a[0]) {
            diff_index = i;
            break;
        }
    }

    // All elements are the same gang
    if (diff_index == -1) {
        no;
        return;
    }

    yes;
    // Connect all different gang nodes to node 1 (index 0)
    for (int i = 1; i < n; ++i) {
        if (a[i] != a[0]) {
            cout << 1 << " " << i + 1 << "\n";
        }
    }

    // Connect same gang nodes to the different gang node
    for (int i = 1; i < n; ++i) {
        if (a[i] == a[0]) {
            cout << diff_index + 1 << " " << i + 1 << "\n";
        }
    }
}

int main() {
    fastio();
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
