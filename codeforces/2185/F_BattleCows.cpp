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
    int n,q; cin>>n>>q;
    int num = 1<<n;
    vi a(num);
    for(auto& it: a) cin>>it;
    vi pref(num+1,0);
    fr(i,num) pref[i+1] =pref[i]^a[i];
    auto get = [&](int l,int r){
        return pref[r+1]^pref[l];
    };
    while(q--){
        int idx,val; cin>>idx>>val;
        --idx;
        int prev = a[idx];
        int ans = 0;
        fr(i,n){
            int sz = 1LL<<i;
            int level = idx/sz;
            bool left = (level%2==0);
            int nlevel = left?(level+1):(level-1);
            int nstart = nlevel*sz, nend = nstart+sz-1;
            int start = level*sz,end = start+sz-1;
            int curr = get(start,end)^prev^val;
            int nxt = get(nstart,nend);
            int add = sz;
            if(left){
                if(curr>=nxt) add = 0;
            }
            else{
                if(curr>nxt) add = 0;
            }
            ans+=add;
        }
        cout<<ans<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}