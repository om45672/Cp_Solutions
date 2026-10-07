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
int n,m,q; 
vector<array<int,3>> edges;
struct DSU{
    int comp_cnt;
    vi par,size;
    DSU(int n): par(n,0),size(n,1),comp_cnt(n){
        iota(all(par),0);
    }
    int find(int x){
        return x==par[x]?x:par[x]=find(par[x]);
    }
    void merge(int u,int v){
        u = find(u),v=find(v);
        if(u==v) return ;
        if(size[v]>size[u]) swap(u,v);
        par[v] = u;
        comp_cnt--;
    }
    int cnt(){
        return comp_cnt;
    }
    int Size(int x){
        return size[find(x)];
    }
};
// Main Function
void solve() {
    cin>>n>>m>>q;
    edges.resize(m);
    for(auto& [w,u,v]: edges) cin>>u>>v>>w,--u,--v;
    sort(all(edges));
    DSU dsu(n);
    int ans = 0;
    vi arr;
    for(auto& [w,u,v]: edges){
        if(dsu.find(u)==dsu.find(v)){
            ans+=w;
            continue;
        }
        dsu.merge(u,v);
        arr.pb(w);
    }
    int Req = dsu.cnt()-1;
    sort(rall(arr));
    auto pref = arr;
    rep(i,1,sz(arr)-1) pref[i]+=pref[i-1];
    pref.insert(begin(pref),0);
    while(q--){
        int x; cin>>x;
        int low =1,high=sz(arr);
        int best = 0;
        while(low<=high){
            int mid = (low+high)>>1;
            if(arr[mid-1]>=(Req+mid)*x){
                best = mid;
                low = mid+1;
            } else high = mid-1;
        }
        int cost = (Req+best)*(Req+best+1)/2*x;
        cout<<ans+pref[best]-cost<<" ";
    }
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}