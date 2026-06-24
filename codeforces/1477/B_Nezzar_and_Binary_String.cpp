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
using vll = vector<ll>;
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
inline int nxt() {
	int x;
	cin >> x;
	return x;
}
 
struct Segtree {
	int n;
	vector<int> to_push;
	vector<int> a;
 
	Segtree(const vector<int>& ar) {
		n = 1;
		while (n < (int)ar.size()) {
			n *= 2;
		}
		a.resize(n + n);
		to_push.resize(n + n, -1);
		for (int i = 0; i < (int)ar.size(); ++i) {
			a[n + i] = ar[i];
		}
		for (int i = n - 1; i > 0; --i) {
			a[i] = a[i + i] + a[i + i + 1];
		}
	}
 
	void push(int v, int len) {
		if (to_push[v] > -1) {
			to_push[v + v] = to_push[v];
			a[v + v] = len / 2 * to_push[v];
			to_push[v + v + 1] = to_push[v];
			a[v + v + 1] = len / 2 * to_push[v];
			to_push[v] = -1;
		}
	}
 
	int get(int v, int l1, int r1, int l, int r) {
		if (l >= r1 || l1 >= r) {
			return 0;
		}
		if (l <= l1 && r >= r1) {
			return a[v];
		}
		push(v, r1 - l1);
		int m = (l1 + r1) / 2;
		return get(v + v, l1, m, l, r) + get(v + v + 1, m, r1, l, r);
	}
 
	int get(int l, int r) {
		return get(1, 0, n, l, r);
	}
 
	void fill(int v, int l1, int r1, int l, int r, int x) {
		if (l >= r1 || l1 >= r) {
			return;
		}
		if (l <= l1 && r >= r1) {
			to_push[v] = x;
			a[v] = (r1 - l1) * to_push[v];
			return;
		}
		push(v, r1 - l1);
		int m = (l1 + r1) / 2;
		fill(v + v, l1, m, l, r, x);
		fill(v + v + 1, m, r1, l, r, x);
		a[v] = a[v + v] + a[v + v + 1];
	}
 
	void fill(int l, int r, int x) {
		fill(1, 0, n, l, r, x);
	}
};
// Main Function
void solve() {
    int n = nxt(), q = nxt();
    string s, f;
    cin >> s >> f;
    vector<pii> qrs(q);
    fr(i, q) qrs[i].ff = nxt() - 1,qrs[i].ss=nxt();
    vi arr(n);
    fr(i, n) arr[i] = f[i] - '0';
    Segtree tree(arr);
    reverse(all(qrs));
    for(auto& [l,r]: qrs){
        int cnt = tree.get(l, r);
        if(cnt*2==r-l)
            print("NO");
        tree.fill(l, r, 2 * cnt < r - l ? 0 : 1);
    }
    fr(i, n) if (tree.get(i, i + 1) != s[i] - '0') print("NO");
    print("YES");
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}