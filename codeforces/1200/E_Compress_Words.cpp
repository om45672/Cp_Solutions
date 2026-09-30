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
const int BASE = chrono::steady_clock::now().time_since_epoch().count()%(MOD-256)+256;
vector<int> pw(1,1);
void init(int n){
    while(sz(pw)<=n){
        pw.pb(pw.back()*BASE%MOD);
    }
}
struct Hash{
    vector<int> h;
    Hash(string& s): h(sz(s)+1,0){
        fr(i,sz(s)) h[i+1] = (h[i]*BASE+s[i])%MOD;
    }
    int sub_hash(int l,int r){
        return (h[r+1]-h[l]*pw[r-l+1]%MOD+MOD)%MOD;
    }
};

// Main Function
void solve() {
    int n; cin>>n;
    vi curr_h = {0}; 
    auto sub_hash = [&](int l,int r){
        return (curr_h[r+1]-curr_h[l]*pw[r-l+1]%MOD+MOD)%MOD;
    };
    string curr_s = "";
    fr(i,n){
        string s; cin>>s;
        Hash hash(s);
        int idx = -1;
        for(int j=0;j<min(sz(curr_s),sz(s));++j){
            if(sub_hash(sz(curr_s)-j-1,sz(curr_s)-1)==hash.sub_hash(0,j)){
                idx = j;
            }
        }
        for(int j=idx+1;j<sz(s);++j){
            curr_h.pb((curr_h.back()*BASE+s[j])%MOD);
            curr_s.pb(s[j]);
        }
    }
    print(curr_s);
}

signed main() {
    OmPatel();
    init(1e6+1);
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}