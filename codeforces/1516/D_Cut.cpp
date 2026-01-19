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
const int MAXX = 1e5;
const int LOG = 20;

// Main Function
void solve() {
    int n,q; cin>>n>>q;
    vi a(n);
    fr(i,n) cin>>a[i];
    vi spf(MAXX+1);
    rep(i,2,MAXX){
        if(spf[i]==0){
            for(int j=i;j<=MAXX;j+=i) if(spf[j]==0) spf[j] = i;
        }
    }    
    spf[0] = 0,spf[1] = 1;
    vector<vi> primes(n);
    fr(i,n){
        int x = a[i];
        int last = -1;
        while(x>1){
            int p = spf[x];
            while(x%p==0) x/=p;
            if(p!=last) primes[i].pb(p),last = p;
        }
    }
    vi nxt(n);
    unordered_map<int,int> vis;
    int r = 0;
    fr(l,n){
        while(r<n){
            bool ok = 1;
            for(auto& p: primes[r]){
                if(vis.find(p)!=vis.end()){
                    ok = 0;
                    break;
                }
            }
            if(!ok) break;
            for(auto& p: primes[r]) vis[p]=r;
            r++;
        }
        nxt[l] = r;
        for(auto& p: primes[l]){
            auto it = vis.find(p);
            if(it!=vis.end() and it->second==l) vis.erase(it);
        }
    }
    vector<vi> up(LOG,vi(n+1));
    fr(i,n) up[0][i] = nxt[i];
    up[0][n] = n;
    rep(k,1,LOG-1) fr(i,n+1){
        int mid = up[k-1][i];
        if(mid<=n) up[k][i] = up[k-1][mid];
        else up[k][i] = n;
    }
    while(q--){
        int l,r; cin>>l>>r;
        --l,--r;
        int pos = l,ans = 0;
        per(k,LOG-1,0){
            int np = up[k][pos];
            if(np<=r){
                pos = np;
                ans+=(1<<k);
            }
        }
        if(pos<=r) ans++;
        cout<<ans<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}