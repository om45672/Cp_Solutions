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
int sum(int f,int l){
    if(f>l)
        return 0LL;
    int res = (l - f + 1) * (f + l);
    res >>= 1;
    return res;
}
// Main Function
void solve() {
    int n, x;
    cin >> n >> x;
    vi d(n);
    int maxi = 0;
    fr(i, n){
        cin >> d[i];
        maxi = max(maxi, d[i]);
    }
    auto temp = d;
    for(auto& it: temp)
        d.pb(it);
    vi pref(2 * n),res_pref(2*n);
    fr(i,sz(d)){
        pref[i] = d[i];
        res_pref[i] = d[i] * (d[i] + 1) / 2;
        if(i){
            pref[i] += pref[i - 1];
            res_pref[i] += res_pref[i - 1];
        }
    }
    auto get_Pref = [&](int l,int r)->int{
        if(l>r)
            return 0LL;
        int ans = pref[r];
        if(l)
            ans -= pref[l - 1];
        return ans;
    };
    auto get_Res = [&](int l,int r)->int{
        if(l>r)
            return 0LL;
        int ans = res_pref[r];
        if(l)
            ans -= res_pref[l-1];
        return ans;
    };
    if(x<=maxi){
        print(sum(maxi - x + 1,maxi));
    }
    // have to take more than 1 months
    // we have to take as few months as possible
    int ans = 0;
    fr(i,2*n){
        if(pref[i]<x)
            continue;
        int low = 0, high = i;
        while(low<=high){
            int mid = (low + high) >> 1;
            if(get_Pref(mid,i)<x)
                high = mid - 1;
            else
                low = mid + 1;
        }
        int rm = get_Pref(high, i) - x;
        ans = max(ans, get_Res(high, i) - sum(1, rm));
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}