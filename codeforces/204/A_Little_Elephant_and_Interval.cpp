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
string s;
int dp[20][2][2][11][11];
int f(int idx=0,bool started = 0,bool tight = 1,int first = 10,int last = 10){
    if(idx==sz(s)){
        if(started and first==last) return 1;
        return 0;
    }
    int& ans = dp[idx][started][tight][first][last];
    if(ans!=-1) return ans;
    ans = 0;
    int lim = tight?s[idx]-'0':9;
    fr(i,lim+1){
        bool newtight = tight and (i==lim);
        bool newstarted = started or (i!=0);
        int newfirst = first;
        int newlast = last;
        if(newstarted){
            if(!started) newfirst = i;
            newlast = i;
            ans+=f(idx+1,1,newtight,newfirst,newlast);
        }
        else ans+=f(idx+1,0,newtight,10,10);
    }
    return ans;
}
// Main Function
void solve() {
    int l,r; cin>>l>>r;
    s = to_string(r);
    memset(dp,-1,sizeof dp);
    int ans = f();
    s = to_string(l-1);
    memset(dp,-1,sizeof dp);
    ans-=f();
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}