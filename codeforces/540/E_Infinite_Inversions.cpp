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
struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n=0):n(n),bit(n+1,0){}
    void add(int i,int v){ for(;i<=n;i+=i&-i) bit[i]+=v; }
    int sum(int i){ int s=0; for(;i;i-=i&-i) s+=bit[i]; return s; }
};
// Main Function
void solve() {
    int n; cin>>n;
    map<int,int> mpp;
    fr(i,n){
        int a,b; cin>>a>>b;
        int va = mpp.count(a)?mpp[a]:a;
        int vb = mpp.count(b)?mpp[b]:b;
        mpp[a] = vb;
        mpp[b] = va;
    }
    vector<pii> v;
    vi pos,val;
    for(auto& it: mpp){
        v.pb(it);
        pos.pb(it.ff);
        val.pb(it.ss);
    }
    sort(all(v));
    sort(all(pos));
    sort(all(val));

    // PART: 1
    auto temp = val;
    temp.erase(unique(all(temp)),temp.end());
    auto id = [&](int x){
        return lower_bound(all(temp),x)-begin(temp)+1;
    };
    Fenwick fw(sz(temp));
    int p1 = 0;
    for(auto& it: v){
        int cid = id(it.ss);
        p1+=fw.sum(sz(temp))-fw.sum(cid);
        fw.add(cid,1);
    }
    // PART: 2
    int p2 = 0;
    for(auto& [x,y]: v){
        if(x==y) continue;
        int total = llabs(x-y)-1;
        int lx = lower_bound(all(pos),min(x,y))-begin(pos);
        int rx = lower_bound(all(pos),max(x,y))-begin(pos);\
        int bet  = rx-lx-1;
        p2+=total-bet;
    }
    print(p1+p2);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}