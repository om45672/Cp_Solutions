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
vector<pii> tree;
vi a,coords;
inline int f(const pii& line,int idx){
    return line.ff*coords[idx]+line.ss;
}
void insert(pii& line,int l,int r,int node){
    int m = (l+r)>>1;
    bool mid = f(line,m)>f(tree[node],m);
    bool left = f(line,l)>f(tree[node],l);
    if(mid) swap(tree[node],line);
    if(l==r) return ;
    else if(left!=mid) insert(line,l,m,2*node);
    else insert(line,m+1,r,2*node+1);
}
int query(int idx,int l,int r,int node){
    int m = (l+r)>>1;
    int curr  = f(tree[node],idx);
    if(l==r) return curr;
    else if(idx<=m) return max(curr,query(idx,l,m,2*node));
    else return max(curr,query(idx,m+1,r,2*node+1));
}
// Main Function
void solve() {
    int n; cin>>n;
    a.assign(n,0);
    fr(i,n) cin>>a[i];
    coords = a;
    sort(all(coords));
    coords.erase(unique(all(coords)),end(coords));
    int m = coords.size();
    vi pref(n);
    pref[0] = a[0];
    rep(i,1,n-1) pref[i] = pref[i-1]+a[i];
    int ans = 0;
    fr(i,n) ans+=a[i]*(i+1);
    int s = ans;
    auto get_id = [&](int val){
        return lower_bound(all(coords),val)-begin(coords);
    };
    tree.assign(4*m+5,{0,-LINF});
    pii temp = {0,0};
    insert(temp,0,m-1,1);
    rep(p,1,n-1){
        int best = query(get_id(a[p]),0,m-1,1);
        int add = best+(pref[p-1]-a[p]*p);
        ans = max(ans,s+add);
        temp = {p,-pref[p-1]};
        insert(temp,0,m-1,1);
    }
    tree.assign(4*m+5,{0,-LINF});
    temp = {n-1,-pref[n-1]};
    insert(temp,0,m-1,1);
    per(p,n-2,0){
        int best = query(get_id(a[p]),0,m-1,1);
        int add = best+(pref[p]-a[p]*p);
        ans = max(ans,s+add);
        temp = {p,-pref[p]};
        insert(temp,0,m-1,1);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}