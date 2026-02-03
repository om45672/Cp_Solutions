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
vector<vi> tree;
vi a;
inline int f(vi line,int idx){
    return line[0]*a[idx]+line[1];
}
void insert(vi line,int l,int r,int node){
    int m = (l+r)>>1;
    bool mid = f(line,m)<f(tree[node],m);
    bool left = f(line,l)<f(tree[node],l);
    if(mid) swap(tree[node],line);
    if(l==r) return ;
    else if(left!=mid) insert(line,l,m,2*node);
    else insert(line,m+1,r,2*node+1);
}
int query(int idx,int l,int r,int node){
    int mid = (l+r)>>1;
    int curr = f(tree[node],idx);
    if(l==r) return curr;
    else if(idx<=mid) return min(curr,query(idx,l,mid,2*node));
    else return min(curr,query(idx,mid+1,r,2*node+1));
}
// Main Function
void solve() {
    int n; cin>>n;
    a.resize(n);
    vi b(n),dp(n,0);
    fr(i,n) cin>>a[i];
    fr(i,n) cin>>b[i];
    if(n==1) print(0);
    tree.assign(4*n+5,{0,LINF});
    dp[0] =0;
    insert({b[0],dp[0]},0,n-1,1);
    rep(i,1,n-1){
        dp[i] = query(i,0,n-1,1);
        insert({b[i],dp[i]},0,n-1,1);
    }
    print(dp.back());
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}