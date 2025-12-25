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
int n;
vi c;
vector<pii> seg;
int dp[2001][2001];
int order[2001][2001];
bool f(int idx=0,int size = 0){
    if(idx==sz(seg)) return size==n;
    if(dp[idx][size]!=-1) return dp[idx][size];
    bool nt = f(idx+1,size);
    bool take = (size+seg[idx].ff<=n) and f(idx+1,size+seg[idx].ff);
    if(take){
        order[idx][size] = 1;
        return dp[idx][size] = 1;
    }
    if(nt){
        order[idx][size] = 0;
        return dp[idx][size] = 1;
    }
    return dp[idx][size] = 0;
}
// Main Function
void solve() {
    cin>>n;
    c.resize(2*n);
    for(auto& it: c) cin>>it;
    memset(dp,-1,sizeof dp);
    memset(order,-1,sizeof order);
    vi A,B;
    // assign a whole decreasing sequence to one of the array at once 
    // at last the size of A and B should be same 
    // now how can we do such optimal assigning in with maintaining the reconstruction also
    // we can to the assigning using dp but can we also maintain the order using another order array
    // first make a dec seg which takes pair(len of dec, idx of starting)
    // do take not take dp [idx][size of a]  (.. if at last size of a == n ..) return true else return false
    // but we need to apply the order thing nicely also (definitely doable)
    fr(i,sz(c)){
        int j=i;
        while(j<sz(c) and c[j]<=c[i]) j++;
        seg.pb({j-i,i});
        i = j-1;
    }
    bool res = f();
    if(!res) print(-1);
    int currSize = 0;
    for(int i=0;i<sz(seg);++i){
        auto [len,start] = seg[i];
        if(order[i][currSize]==1){
            rep(j,start,start+len-1) A.pb(c[j]);
            currSize+=len;
        }
        else{
            rep(j,start,start+len-1) B.pb(c[j]);
        }
    }
    for(auto& it: A) cout<<it<<" "; cout<<endl;
    for(auto& it: B) cout<<it<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}