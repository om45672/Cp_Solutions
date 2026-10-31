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

// Main Function
void solve() {
    int n,k; cin>>n>>k;
    string s; cin>>s;
    for(int i=k;i<n;++i){
        if(s[i]==s[i-k]) continue;
        if(s[i]=='?' or s[i-k]=='?'){
            if(s[i]=='?' and s[i-k]=='?') continue;
            else if(s[i]=='?') s[i] = s[i-k];
            else s[i-k] = s[i]; 
        } else print("NO");
    }
    vi one(n,0),zero(n,0),que(n,0);
    fr(i,n){
        if(s[i]=='0') zero[i]++;
        else if(s[i]=='1') one[i]++;
        else que[i]++;
        if(i) one[i]+=one[i-1],zero[i]+=zero[i-1], que[i]+=que[i-1];
    }
    auto chk = [&](int l,int r){
        int o = one[r]-(l?one[l-1]:0);
        int z = zero[r]-(l?zero[l-1]:0);
        int mark = que[r]-(l?que[l-1]:0);
        mark-=abs(o-z);
        return(mark>=0) and (mark%2==0);
    };
    for(int i=k-1;i<n;++i) if(!chk(i-k+1,i)) print("NO");
    yes;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}