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
#define mp make_pair
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
const int m = 32;
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n);
    fr(i,n) cin>>a[i];
    a.insert(begin(a),0);
    rep(i,1,n){
        a[i]^=a[i-1];
    }
    vi f(n+1);
    rep(i,1,n) f[i] = a[i]^a[i-1];
    vi aage(m),peeche(m);
    rep(i,1,n) fr(j,m) aage[j]+=((a[i]>>j)&1);
    int ans = 0;
    rep(i,1,n){
        per(j,m-1,0) if((f[i]>>j)&1){
            ans+=aage[j]*peeche[j];
            ans+=(n-i+1-aage[j])*(i-peeche[j]);
            break;
        }
        fr(j,m){
            if((a[i]>>j)&1){
                aage[j]--;
                peeche[j]++;
            }
        }
    }
    cout<<ans<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}