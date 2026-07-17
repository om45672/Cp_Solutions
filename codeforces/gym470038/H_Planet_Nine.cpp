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
int get(int b,int k){
    if(k==0) return b;
    string bb = (b==0 and k>0)?"":to_string(b);
    string ones(k,'1');
    string val = ones+bb;
    return stoll(val);
}
// Main Function
void solve() {
    int a,b; cin>>a>>b;
    if(a==b) print("Stable\n0");
    int k = (a-b)%9;
    if(k<0) k+=9;
    int val = get(b,k);
    while(val<a){
        k+=9;
        val = get(b,k);
    }
    int x = (val-a)/9;
    cout<<"Stable\n";
    cout<<(x>0)+(k>0)<<'\n';
    if(x>0) cout<<"+ "<<x<<'\n';
    if(k>0) cout<<"- "<<k<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}