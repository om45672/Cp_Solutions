#include <iostream>
#include <vector>
#include <numeric>

using namespace std;
void solve() {
    int n;
    cin >> n;
    vector<int> t(n);
    bool all_same = true;
    for (int i = 0; i < n; ++i) {
        cin >> t[i];
        if (i > 0 && t[i] != t[0]) {
            all_same = false;
        }
    }
    if (all_same) {
        cout << 1 << "\n";
        for (int i = 0; i < n; ++i) {
            cout << 1 << " ";
        }
        cout << "\n";
        return;
    }
    if (n % 2 == 0) {
        cout << 2 << "\n";
        for (int i = 0; i < n; ++i) {
            cout << (i % 2) + 1 << " ";
        }
        cout << "\n";
        return;
    }
    int same_pair_idx = -1;
    for (int i = 0; i < n; ++i) {
        if (t[i] == t[(i + 1) % n]) {
            same_pair_idx = i;
            break;
        }
    }

    if (same_pair_idx != -1) {
        cout << 2 << "\n";
        vector<int> c(n);
        int start_node = (same_pair_idx + 1) % n;
        c[start_node] = 1;
        
        for (int i = 1; i < n; ++i) {
            int current_node = (start_node + i) % n;
            int prev_node = (start_node + i - 1 + n) % n;

            if (t[current_node] != t[prev_node]) {
                c[current_node] = 3 - c[prev_node];
            } else {
                c[current_node] = c[prev_node];
            }
        }
        
        for (int i = 0; i < n; ++i) {
            cout << c[i] << " ";
        }
        cout << "\n";
    } else {
        cout << 3 << "\n";
        for (int i = 0; i < n - 1; ++i) {
            cout << (i % 2) + 1 << " ";
        }
        cout << 3 << "\n";
    }
}

int main() {
    // Optimize C++ I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    cin >> q;
    while (q--) {
        solve();
    }
    return 0;
}