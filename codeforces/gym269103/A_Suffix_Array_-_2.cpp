#include <bits/stdc++.h>
using namespace std;
#define int long long

using ull = unsigned long long;
const int NN = 1000005;
const ull BASE = 911382323; // fixed random base

ull p[NN], h[NN];
string s;

void pre(const string &s) {
    int n = s.size();
    p[0] = 1; h[0] = 0;
    for (int i = 0; i < n; i++) {
        p[i+1] = p[i] * BASE;
        h[i+1] = h[i] * BASE + (unsigned char)s[i];
    }
}

inline ull sub_hash(int l, int r) { // substring [l, r)
    return h[r] - h[l] * p[r-l];
}

int lcp(int i, int j) {
    int n = s.size();
    int lo = 0, hi = min(n-i, n-j);
    while (lo < hi) {
        int mid = (lo + hi + 1) >> 1;
        if (sub_hash(i, i+mid) == sub_hash(j, j+mid))
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> s;
    int n = s.size();
    pre(s);

    vector<int> Suffix(n);
    iota(Suffix.begin(), Suffix.end(), 0);

    auto lesser = [&](int i, int j) {
        int li = n - i, lj = n - j;
        int k = lcp(i, j);
        if (k == min(li, lj)) return li < lj;
        return s[i+k] < s[j+k];
    };

    sort(Suffix.begin(), Suffix.end(), lesser);
    cout<<Suffix.size()<<" ";
   for(auto& it: Suffix) cout<<it<<" "; cout<<endl;
    return 0;
}
