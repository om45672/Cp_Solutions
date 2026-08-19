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
struct Fenwick{
    int n;
    vi bit, cnt;
    Fenwick(int n): n(n),bit(n+1,0),cnt(n+1,0){}
    void add(int i,int v){
        for (; i < n;i+=i&-i)
        bit[i] += v, cnt[i] += 1;
    }
    int get_sum(int i){
        int s = 0;
        for (; i > 0;i-=i&-i)
        s += bit[i];
        return s;
    }
    int get_cnt(int i){
        int c = 0;
        for (; i > 0;i-=i&-i)
        c += cnt[i];
        return c;
    }
};
// Main Function
void solve() {
    int n;
    cin >> n;
    vector<pii> arr(n);
    vi temp;
    fr(i, n) cin >> arr[i].ff;
    fr(i, n) cin >> arr[i].ss,temp.pb(arr[i].ss);
    sort(all(arr));
    sort(all(temp));
    temp.erase(unique(all(temp)), end(temp));
    auto getID = [&](int val){
        return lower_bound(all(temp),val)-begin(temp)+1;
    };
    int ans = 0;
    Fenwick ft(sz(temp)+1);
    for(auto& [x,v]: arr){
        int smalls = ft.get_sum(getID(v));
        int smallc = ft.get_cnt(getID(v));
        ans += (x * smallc) - smalls;
        ft.add(getID(v), x);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}