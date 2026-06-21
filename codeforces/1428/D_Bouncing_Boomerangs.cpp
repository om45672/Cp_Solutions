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
const int N = 200200;
int n;
int a[N], b[N];
vector<pii> ans;
// Main Function
void solve() {
    cin >> n;
    rep(i, 1, n) cin >> a[i];
    int x = n + 1;
    vi ones;
    int lst23 = n + 1;
    for (int i = n; i > 0;--i){
        if(a[i]==0)
            continue;
            if(x==n+1 and a[i]>1)
                print(-1);
            if(a[i]==1){
                x--;
                ans.pb({x, i});
                b[i] = x;
                ones.pb(i);
            } else if(a[i]==2){
                if(ones.empty())
                    print(-1);
                int v = ones.back();
                ones.pop_back();
                b[i] = b[v];
                ans.pb({b[i], i});
                lst23 = i;
            } else if(a[i]==3){
                x--;
                int v = n + 1;
                if(lst23!=n+1){
                    v = lst23;
                } else if(!ones.empty()){
                    v = ones.back();
                    ones.pop_back();
                } else
                    print(-1);
                ans.pb({x, v});
                ans.pb({x, i});
                b[i] = x;
                lst23 = i;
            } else
                throw;
            assert(x >= 1);
    }
    cout << sz(ans) << '\n';
    for(auto& [x,y]: ans)
        cout << x << " " << y << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}