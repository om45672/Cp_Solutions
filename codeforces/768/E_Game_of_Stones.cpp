#include <bits/stdc++.h>
using namespace std;

// memoization map: key = (stones, used_mask)
unordered_map<long long, int> memo;
int grundy_precalc[61]; // stores G(s, 0) for s = 0..60

// Pack (stones, mask) into one long long key
inline long long encode(int stones, long long mask) {
    return (mask << 7) | stones; // 7 bits for stones (0..127) is enough
}

// Recursive function to compute Grundy number
int getGrundy(int stones, long long usedMask) {
    if (stones == 0) return 0;

    long long key = encode(stones, usedMask);
    if (memo.count(key)) return memo[key];

    unordered_set<int> reachable;
    for (int x = 1; x <= stones; x++) {
        if ((usedMask >> (x - 1)) & 1) continue; // skip if x is already used
        int g = getGrundy(stones - x, usedMask | (1LL << (x - 1)));
        reachable.insert(g);
    }

    // mex (minimum excluded value)
    int mexVal = 0;
    while (reachable.count(mexVal)) mexVal++;

    return memo[key] = mexVal;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Precompute grundy for 0..60 with usedMask = 0
    for (int s = 0; s <= 60; s++) {
        grundy_precalc[s] = getGrundy(s, 0);
    }

    int t=1;
    // cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int xorVal = 0;
        for (int i = 0; i < n; i++) {
            int s;
            cin >> s;
            xorVal ^= grundy_precalc[s];
        }

        if (xorVal == 0)
            cout << "YES\n";
        else
            cout << "NO\n";
    }

    return 0;
}
