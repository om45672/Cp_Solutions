// editorial's soln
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
const int N = 200'005;
vi pp,divs[N];

void pre(){
    for(int i=2;i<N;++i){
        bool is_prime = 1;
        for(int j=2;j*j<=i;++j){
            if(i%j==0){
                is_prime = false;
                break;
            }
        }
        if(is_prime){
            for(int k=i;k<N;k*=i) pp.pb(k);
        }
    }
    sort(all(pp));
    fr(i,sz(pp)){
        for(int j=pp[i];j<N;j+=pp[i]) divs[j].pb(i);
    }
}
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n);
    int v = 0;
    while(v<sz(pp) and pp[v]<=n) v++;
    if(v<sz(pp)) v++;
    vector<vi> occ(v);
    fr(i,n){
        cin>>a[i];
        for(auto& it: divs[a[i]]) if(it<v) occ[it].pb(i);
    }
    vector<vector<pii>> qs(n);
    fr(i,v){
        int last = -1;
        for(auto& idx: occ[i]){
            if(last+1<idx) qs[idx-1].pb({i,last+1});
            last = idx;
        }
        if(last+1<n) qs[n-1].pb({i,last+1});
    }
    vi seg(2*v,-1);
    auto update = [&](int i,int val){
        for(seg[i+=v]=val;i>1;i>>=1) seg[i>>1] = min(seg[i],seg[i^1]);
    };
    auto query = [&](int l,int r){
        int res = INF;
        for(l+=v,r+=v+1;l<r;l>>=1,r>>=1){
            if(l&1) res = min(res,seg[l++]);
            if(r&1) res = min(res,seg[--r]);
        }
        return res;
    };
    vi valid(v,0);
    fr(i,n){
        for(auto& it: divs[a[i]]) if(it<v) update(it,i);
        for(auto& q: qs[i]){
            if(q.ff==0 or query(0,q.ff-1)>=q.ss) valid[q.ff] = 1;
        }
    }
    vi ans;
    fr(i,v) if(valid[i]) ans.pb(pp[i]);
    cout<<sz(ans)<<'\n';
    fr(i,sz(ans)) cout<<ans[i]<<" "; cout<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    pre();
    while (_ --> 0x0) solve();
    return 0;
}