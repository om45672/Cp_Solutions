#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = int;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
#define vf views::filter
const int MOD = 1e9 + 7;
const int mod = MOD-7;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << '\n'; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
struct PST {
    struct Node {
        int lc, rc;
        int sumA, sumB;
    };
    int sz;
    int maxi;
    vector<Node> tree;
    vector<int> roots;

    PST(int n, int maxi, int maxn) {
        sz = 0;
        this->maxi = maxi;
        tree.resize(10000000);
        roots.assign(n + 1, 0);
    }

    int update(int p, int l, int r, int ql, int qr, int A, int B) {
        if (ql > r || qr < l) return p;
        int np = ++sz;
        tree[np] = tree[p];
        if (ql <= l && r <= qr) {
            tree[np].sumA += A;
            tree[np].sumB += B;
            return np;
        }
        int mid = (l+r)>>1;
        tree[np].lc = update(tree[p].lc, l, mid, ql, qr, A, B);
        tree[np].rc = update(tree[p].rc, mid + 1, r, ql, qr, A, B);
        return np;
    }

    int query(int p, int l, int r, int x) {
        if (!p) return 0;
        int ans = tree[p].sumA * x + tree[p].sumB;
        if (l == r) return ans;
        int mid = (l+r)>>1;
        if (x <= mid) return ans + query(tree[p].lc, l, mid, x);
        else return ans + query(tree[p].rc, mid + 1, r, x);
    }

    void add(int i, int x1, int x2, int y1, int a, int b, int y2) {
        int rt = roots[i - 1];
        rt = update(rt, 0, maxi, 0, x1, 0, y1);
        if (x1 + 1 <= x2) rt = update(rt, 0, maxi, x1 + 1, x2, a, b);
        if (x2 < maxi) rt = update(rt, 0, maxi, x2 + 1, maxi, 0, y2);
        roots[i] = rt;
    }

    int get(int l, int r, int x) {
        return query(roots[r], 0, maxi, x) - query(roots[l - 1], 0, maxi, x);
    }
};
const int X = (int)2e5;
const int N = 75000;
// Main Function
void solve() {
    int n; cin>>n;
    PST pst(n,X,4*N);
    vi pref(n+1,0);
    int maxi = -1;
    for (int i = 1; i <= n; ++i) {
        int x1, x2;
        int y1, a, b, y2;
        cin >> x1 >> x2 >> y1 >> a >> b >> y2;
        maxi = max({maxi,x1,x2});
        pref[i] = pref[i - 1] + y2;
        pst.add(i, x1, x2, y1, a, b, y2);
    }
    int m;
    cin >> m;
    int last = 0;
    
    for (int i = 0; i < m; ++i) {
        int l, r, x;
        cin >> l >> r >> x;
        
        x = (x + last) % mod;
        int ans = 0;

        if (x > maxi) {
            ans = pref[r] - pref[l - 1];
        } else {
            ans = pst.get(l, r, x);
        }
        
        cout << ans << "\n";
        last = ans;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}