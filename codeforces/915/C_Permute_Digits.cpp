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
string a,b; 
string ans;
int freq[10];
int dp[20][2];
bool dfs(int pos = 0,bool tight = 1){
    if(pos==sz(a)) return 1;
    if(dp[pos][tight]!=-1) return dp[pos][tight];
    for(int d=9;d>=0;--d){
        if(!freq[d]) continue;
        if(pos==0 and d==0) continue;
        if(tight and d>b[pos]-'0') continue;
        freq[d]--;
        ans.pb(char('0'+d));
        bool ntight = tight and (d==b[pos]-'0');
        if(dfs(pos+1,ntight)) return dp[pos][tight] = 1;
        ans.pop_back();
        freq[d]++;
    }
    return dp[pos][tight] = 0;
}
// Main Function
void solve() {
    memset(dp,-1,sizeof dp);
    cin>>a>>b;
    if(sz(a)<sz(b)){
        sort(rall(a));
        cout<<a<<endl;
        return ;
    }
    for(auto& it: a) freq[it-'0']++;
    dfs(); 
    cout<<ans<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}