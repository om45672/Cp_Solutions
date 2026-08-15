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
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
// Global
struct S{
    int s,f,c,r;
};
vi a;
bool chk(int v,S& st){
    int maxi = v/st.c;
    int curr = st.s;
    int ref = 0;
    while(curr<st.f){
        if(a[curr+1]-a[curr]>maxi) return false;
        int nxt = curr;
        while(nxt+1<=st.f and a[nxt+1]-a[curr]<=maxi) nxt++;
        curr =nxt;
        if(curr<st.f){
            ref++;
            if(ref>st.r) return false; 
        }
    }
    return true;
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    a.resize(n+1);
    rep(i,1,n) cin>>a[i];
    vector<S> t(m);
    fr(i,m){
        cin>>t[i].s>>t[i].f>>t[i].c>>t[i].r;
    }
    shuffle(all(t),rng);
    int maxi =0;
    fr(i,m){
        if(chk(maxi,t[i])) continue;
        int low = maxi+1;
        int high = 2e18;
        while(low<=high){
            int mid = (low+high)>>1;
            if(chk(mid,t[i])) high = mid-1;
            else low = mid+1;
        }
        maxi = low;
    }
    cout<<maxi<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}