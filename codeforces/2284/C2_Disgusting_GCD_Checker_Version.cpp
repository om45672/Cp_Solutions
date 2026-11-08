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
vi p,f,g;
const int N = 110'000;
void pre(){
    p.assign(N,1);
    f.assign(N,0);
    g.assign(N,0);
    for(int i=2;i<N;++i)
    for(int j=i+i;j<N;j+=i) p[j] = false;
}
// Main Function
void solve() {
    int a,b; cin>>a>>b;
    if(a==b) print(0);
    if(gcd(a,b)==1){
        cout<<"1\n"<<b-a<<endl;
        return ;
    }
    for(int i=a+1;i<b;++i){
        if(gcd(a,i-a)==1 and gcd(b,b-i)==1){
            cout<<"2\n"<<i-a<<" "<<b-i<<endl;
            return ;
        }
    }
    f[a] = 0;
    for(int i=a+1;i<=b;++i){
        f[i] = LINF;
        for(int j=a;j<i;++j){
            if(gcd(i,j)==1 and f[j]+1<f[i]){
                f[i] = f[j]+1;
                g[i] = j;
            }
        }
    }
    vi ans;
    while(b!=a){
        ans.pb(b-g[b]);
        b = g[b];
    }
    cout<<sz(ans)<<endl;
    while(sz(ans)){
        cout<<ans.back()<<" \n"[sz(ans)==1];
        ans.pop_back();
    }
}

signed main() {
    OmPatel();
    pre();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}