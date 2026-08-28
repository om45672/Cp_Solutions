#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
#define vf views::filter
const int MOD = 1e9 + 7;
const int mod = 998244353;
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
struct Line {
    long long m, b; // y = m*x + b
    Line(long long _m = 0, long long _b = (long long)4e18) : m(_m), b(_b) {}
    long long value(long long x) const {
        return m * x + b;
    }
};
struct LiChao {

    struct Node {
        Line line;
        Node *l, *r;
        Node(Line v) : line(v), l(nullptr), r(nullptr) {}
    };

    const long long INF = (long long)4e18;
    long long L, R; // x-domain
    Node* root;

    LiChao(long long _L, long long _R) : L(_L), R(_R) {
        root = nullptr;
    }

    void add_line(Line newLine) {
        add_line(root, L, R, newLine);
    }

    void add_line(Node* &node, long long l, long long r, Line newLine) {
        if (!node) {
            node = new Node(newLine);
            return;
        }

        long long mid = (l + r) >> 1;

        bool left = newLine.value(l) < node->line.value(l);
        bool m = newLine.value(mid) < node->line.value(mid);

        if (m) {
            swap(node->line, newLine);
        }

        if (r - l == 1) return;

        if (left != m) {
            add_line(node->l, l, mid, newLine);
        } else {
            add_line(node->r, mid, r, newLine);
        }
    }

    long long query(long long x) const {
        return query(root, L, R, x);
    }

    long long query(Node* node, long long l, long long r, long long x) const {
        if (!node) return INF;

        long long res = node->line.value(x);
        if (r - l == 1) return res;

        long long mid = (l + r) >> 1;
        if (x < mid && node->l) {
            res = min(res, query(node->l, l, mid, x));
        } else if (x >= mid && node->r) {
            res = min(res, query(node->r, mid, r, x));
        }
        return res;
    }
};
// Main Function
void solve() {
    int n; cin>>n;
    vector<pii> arr(n);
    for(auto& [x,y]: arr) cin>>x>>y;
    sort(all(arr));
    vector<pii> a;
    int cmax = -1;
    per(i,n-1,0){
        if(arr[i].ss<=cmax) continue;
        a.pb(arr[i]);
        cmax  = arr[i].ss;
    }
    reverse(all(a));
    n = a.size();
    vi dp(n,LINF);
    LiChao st(0,INF);
    fr(i,n){
        int c = i?dp[i-1]:0;
        int m = a[i].ss;
        st.add_line({m,c});
        dp[i] = st.query(a[i].ff);
    }
    cout<<dp[n-1]<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}