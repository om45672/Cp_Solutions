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
vi get(vi& p,int lim){
    vi vals;
    auto dfs = [&](this auto&& dfs,int idx=0,int cur=1)->void{
        if(idx==sz(p))
            return vals.pb(cur);
        int x = cur;
        while(x<=lim){
            dfs(idx + 1, x);
            if(x>lim/p[idx])
                break;
            x *= p[idx];
        }
    };
    dfs();
    return vals;
}
// Main Function
void solve() {
    int n;
    cin >> n;
    vi p(n);
    fr(i, n) cin >> p[i];
    sort(all(p));
    vi p1, p2;
    fr(i,n){
        if(i&1)
            p2.pb(p[i]);
        else
            p1.pb(p[i]);
    }
    int k;
    cin >> k;
    vi arr1 =  get(p1,LINF);
    vi arr2 = get(p2, LINF);
    sort(all(arr1));
    sort(all(arr2));
    auto chk = [&](int mid) -> bool {
        int ans = 0;
        int j = sz(arr2) - 1;
        for(int i = 0; i < sz(arr1); i++){
            while(j >= 0 && arr1[i] > mid / arr2[j])
                j--;
            ans += (j + 1);
            if(ans >= k)
                return 1;
        }
        return 0;
    };
    int low = 0, high = LINF;
    while(low<=high){
        int mid = (low + high) >> 1;
        if(chk(mid))
            high = mid - 1;
        else
            low = mid + 1;
    }
    print(low);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}