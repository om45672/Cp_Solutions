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
/*
    ****** CM decider question :( **********
    <=> can we do the relax indeg dag meathod??
    <=> but can't get the edges whit this queries
    <=> n==15 fac(15)? 1e14 :<
    <=> still n*(n+1)/2 is like 105 
    <=> can't i just check recursively tho...
    <=> since lexico we can just keep adding  till new is not found
*/
int n;
int dp[31];
int vis[31][31];
int total = 1;
vector<pii> dag;
vi query(int x){
    cout<<"? "<<x<<endl;
    int m; cin>>m;
    if(m==0) return {};
    vi res(m);
    fr(i,m) cin>>res[i];
    return res;
}
int f(int node,int d=0){
    int curr=1;
    while(1){
        auto nxt = query(total);
        if(nxt.empty()) break;
        if(sz(nxt)<=d) break;
        if(nxt[d]!=node) break;
        int nxt_node = nxt[d+1];
        if(!vis[node][nxt_node]){
            dag.pb({node,nxt_node});
            vis[node][nxt_node] = 1;
        }
        total++;
        if(dp[nxt_node]!=-1){
            curr+=dp[nxt_node];
            total+=dp[nxt_node];
            total--;
        }
        else{
            curr+=f(nxt_node,1+d);
        }
    }
    return dp[node] = curr;
}
// Main Function
void solve() {
    cin>>n;
    dag.clear();
    total = 1;
    memset(dp,-1,sizeof dp);
    memset(vis,0,sizeof vis);
    rep(i,1,n){
        if(dp[i]!=-1){
            total+=dp[i];
        }
        else{
            total++;
            f(i);
        }
    }
    cout<<"! "<<sz(dag)<<endl;
    for(auto& [x,y]: dag) cout<<x<<" "<<y<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    // int fac = 1;
    // rep(i,1,15) fac*=i;
    // cout<<fac<<endl;
    return 0;
}