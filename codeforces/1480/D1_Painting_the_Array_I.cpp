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
int n;
vi a;
int segs(vi& arr){
    int ans = 0;
    int m = sz(arr);
    for (int i = 0; i < m;++i){
        int j = i;
        while(j<m and arr[i]==arr[j])
            j++;
        ans++;
        i = j - 1;
    }
    return ans;
}
// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    vector<vi> vals(n + 1);
    fr(i, n){
        cin >> a[i];
        vals[a[i]].pb(i);
    }
    auto nxt = [&](int val, int pos){
        if(val==-1)
            return INF;
        auto it = upper_bound(all(vals[val]), pos);
        if(it == vals[val].end()) return INF;
        return *it;
    };
    int x = -1, y = -1;
    int ans = 0;
    fr(i,n){
        int v = a[i];
        if(x==v and y==v)
            continue;
        else if(x==v){
            y = v;
            ans++;
        } else if(y==v){
            x = v;
            ans++;
        } else{
            int i1 = nxt(x, i);
            int i2 = nxt(y, i);
            if(i1<i2)
                x = v;
            else
                y = v;
            ans++;
        }
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}