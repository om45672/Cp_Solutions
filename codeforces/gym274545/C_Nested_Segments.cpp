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
int block;
bool cmp(const pair<pii,int>& a, const pair<pii,int>& b){
    int A = a.ff.ff/block;
    int B = b.ff.ff/block;
    if(A!=B) return A<B;
    return a.ff.ss<b.ff.ss;
}
// Main Function
void solve() {
    int n; cin>>n;
    vi arr(2*n+1);
    rep(i,1,2*n) cin>>arr[i];
    vector<pii> pos(n+1,{-1,-1});
    rep(i,1,2*n){
        int x = arr[i];
        if(pos[x].ff==-1) pos[x].ff = i;
        pos[x].ss = i;
    }
    vector<pair<pii,int>> q;
    for(int i=1;i<=n;++i){
        q.pb({pos[i],i});
    }
    block = sqrt(2*n);
    sort(all(q),cmp);
    vi freq(n+1,0);
    vi ans(n+1);
    int curr =0;
    auto add = [&](int idx){
        int x =arr[idx];
        if(freq[x]==1) curr++;
        freq[x]++;
    };
    auto remove = [&](int idx){
        int x = arr[idx];
        if(freq[x]==2) curr--;
        freq[x]--;
    };
    int l = 1,r=0;
    for(auto& qq: q){
        int L = qq.ff.ff;
        int R = qq.ff.ss;
        int id = qq.ss;
        while(l>L) add(--l);
        while(r<R) add(++r);
        while(l<L) remove(l++);
        while(r>R) remove(r--);
        ans[id] = curr-1;
    }
    rep(i,1,n) cout<<ans[i]<<" \n"[i==n];
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}