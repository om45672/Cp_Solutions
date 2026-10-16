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
    int n; cin>>n;
    string s; cin>>s;
    map<char,vi> mpp;
    const string temp = "2056",ff = "2025",ss="2026";
    fr(i,n){
        if(temp.find(s[i])!=string::npos) mpp[s[i]].pb(i);
    }
    vector diff(3,vi(n+5,0));
    fr(i,n){
        int idx = i,pos=0,total = (i+1)*(n-i);
        while(pos<sz(ff)){
            auto& vec = mpp[ff[pos]];
            auto it = lower_bound(all(vec),pos==0?i:idx+1);
            if(it==vec.end()) break;
            idx = *it; ++pos;
        }
        int r1 = -1,r2=n;
        if(pos==sz(ff)) r1 = idx;
        idx = i,pos=0;
        while(pos<sz(ss)){
            auto& vec = mpp[ss[pos]];
            auto it = lower_bound(all(vec),pos==0?i:idx+1);
            if(it==vec.end()) break;
            idx = *it; ++pos;
        }
        if(pos==sz(ss)) r2 = idx;
        if(r1==-1 or r1>=r2) continue;
        diff[0][i]+=(r2-r1);
        diff[0][r1+1]-=(r2-r1);
        if(r1+1<r2){
            diff[1][r1+1]+=r2;
            diff[1][r2]-=r2;
            diff[2][r1+1]++;
            diff[2][r2]--;
        }
    }
    int curr=0,r2=0,cnt=0;
    fr(i,n){
        curr+=diff[0][i];
        r2+=diff[1][i];
        cnt+=diff[2][i];
        int total = (i+1)*(n-i);
        int bad = curr+(r2-i*cnt);
        cout<<total-bad<<" ";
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