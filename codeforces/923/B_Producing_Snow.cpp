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
struct VenicSet{
    multiset<int> s;
    int water = 0;
    void add(int x){
        s.insert(x + water);
    }
    void updateAll(int x){
        water += x;
    }
    int remove(){
        int x = *s.begin();
        s.erase(s.begin());
        return x - water;
    }
    int size(){
        return s.size();
    }
    int min(){
        return *s.begin() - water;
    }
};
// Main Function
void solve() {
    int n;
    cin >> n;
    vi v(n), t(n);
    fr(i, n) cin >> v[i];
    fr(i, n) cin >> t[i];
    VenicSet st;
    fr(i,n){
        st.add(v[i]);
        st.updateAll(t[i]);
        int ans = st.size() * t[i];
        while(st.size() and st.min()<=0)
            ans += st.remove();
        cout << ans << " \n"[i==n-1];
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}