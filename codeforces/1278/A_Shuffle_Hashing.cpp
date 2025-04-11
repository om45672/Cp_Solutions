#include <bits/stdc++.h>
using namespace std;

void OmPatel() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

bool isPermutationInHash(const string &p, const string &h) {
    if (p.size() > h.size()) return false;

    vector<int> freqP(26, 0), freqH(26, 0);

    // Count frequency in p
    for (char c : p) freqP[c - 'a']++;

    int n = p.size();

    // First window
    for (int i = 0; i < n; ++i)
        freqH[h[i] - 'a']++;

    if (freqP == freqH) return true;

    // Sliding window
    for (int i = n; i < h.size(); ++i) {
        freqH[h[i] - 'a']++;
        freqH[h[i - n] - 'a']--;  // Remove the leftmost char of previous window
        if (freqP == freqH) return true;
    }

    return false;
}

void solve() {
    string p, h;
    cin >> p >> h;

    if (isPermutationInHash(p, h))
        cout << "YES\n";
    else
        cout << "NO\n";
}

int main() {
    OmPatel();
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
