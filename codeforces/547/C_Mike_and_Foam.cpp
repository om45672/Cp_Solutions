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
const int N = 5e5+5;
int freq[N],cnt[N],mu[N];
void pre(){
    mu[1] = 1;
    vi composite(N,0),primes;
    rep(i,2,N-1){
        if(!composite[i]){
            primes.pb(i);
            mu[i] = -1;
        }
        for(auto& p: primes){
            if((i*p)>=N) break;
            composite[i*p] = 1;
            if(i%p==0){
                mu[i*p] = 0;
                break;
            }
            mu[i*p] = -mu[i]; // bsdk template to sahi se like le.........
        }
    }
}
// Main Function
void solve() {
    int n,q; cin>>n>>q;
    vi a(n); fr(i,n) cin>>a[i];
    vi vis(n,0);
    int gc =0;
    auto divs = [&](int x){
        vi d;
        for(int j=1;j*j<=x;++j){
            if(x%j==0){
                d.pb(j);
                if(j*j!=x) d.pb(x/j);
            }
        }
        return d;
    };
    fr(_,q){
        int x; cin>>x; --x;
        int v = a[x];
        if(!vis[x]){
            for(auto& d: divs(v)){
                gc+=mu[d]*cnt[d];
                cnt[d]++;
            }
        } else{
            for(auto& d: divs(v)){
                cnt[d]--;
                gc-=mu[d]*cnt[d];
            }
        }
        vis[x] = 1-vis[x];
        cout<<gc<<'\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    pre();
    while (_ --> 0x0) solve();
    return 0;
}