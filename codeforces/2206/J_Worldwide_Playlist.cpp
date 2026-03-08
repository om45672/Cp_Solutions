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
#define print(x) do{ cout << x << endl; return; } while(0)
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

// Main Function
void solve() {
    int n, d;
    cin >> n >> d;
    vi a(n), b(n);
    vi inva(n + 1), invb(n + 1);
    fr(i, n) cin >> a[i],inva[a[i]] =i;
    fr(i, n) cin >> b[i],invb[b[i]] = i;
    int rounds = 0;
    for (int i = 1; i < n;++i){
        if(inva[b[i-1]]>inva[b[i]])
            rounds++;
    }
    cout << rounds*n + inva[b.back()]-n+1<<endl;
    while(--d){
        int c, x, y;
        cin >> c >> x >> y;
        --x,--y;
        vi chg;
        if(c&1){
            chg = {invb[a[x]], invb[a[x]] + 1, invb[a[y]], invb[a[y]] + 1};
        }
        else
            chg = {x, x + 1, y, y + 1};
        sort(all(chg));
        chg.erase(unique(all(chg)), end(chg));
        for(auto& i: chg){
            if(i and i<n){
                if(inva[b[i-1]]>inva[b[i]])
                    rounds--;
            }
        }
        if(c&1){
            swap(inva[a[x]], inva[a[y]]);
            swap(a[x], a[y]);
        }
        else{
            swap(invb[b[x]], invb[b[y]]);
            swap(b[x], b[y]);
        }
        for(auto& i: chg){
            if(i and i<n){
                if(inva[b[i-1]]>inva[b[i]])
                    rounds++;
            }
        }
        cout << rounds * n + inva[b.back()] - n + 1 << endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}