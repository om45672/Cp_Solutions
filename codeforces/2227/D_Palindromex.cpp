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
bool is_pal(vi& a,int i,int j){
    if(i<0)
        return 0;
    if(j>=sz(a))
        return 0;
    while(i<j){
        if(a[i]!=a[j])
            return 0;

        i++, j--;
    }
    return 1;
}
// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(2 * n);
    int ff = -1, ss = -1;
    fr(i, 2*n){
        cin >> a[i];
        if(a[i]==0){
            if(ff==-1)
                ff = i;
            ss = i;
        }
    }
    auto get = [&](int l,int r){
        if(l<0 || r>=2*n || l > r) return 1LL;
        set<int> st;
        rep(k, l, r) st.insert(a[k]);
        int mex = 0;
        while(st.count(mex)) mex++;
        return mex;
    };

    auto get1 = [&](int i,int j)->int{
        if(i < 0 || j >= 2*n || a[i] != a[j]) return 1LL;
        while(i - 1 >= 0 && j + 1 < 2*n && a[i-1] == a[j+1]){
            i--; j++;
        }
        return get(i, j);
    };

    int ans = 1;
    ans = max(ans, get1(ff, ff)); 
    ans = max(ans, get1(ss, ss));
    if(is_pal(a, ff, ss))
        ans = max(ans, get1(ff, ss));

    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}