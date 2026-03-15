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
#define print(x) do{ cout << x << endl; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "Yes\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global

// Main Function
void solve() {
    int n;
    cin >> n;
    vector<string> s(n+1);
    rep(i,1,n) cin >> s[i];
    rep(i, 1, n) s[i].insert(begin(s[i]), '#');
    rep(i, 1, n) if (s[i][i] != '1') print("No");
    vector<pii> ans;
    
    rep(i,1,n) rep(j,1,n){
        if(i!=j and s[i][j]=='1'){
            bool poss = 1;
            rep(k,1,n){
                if(k!=i and k!=j and s[i][k]=='1' and s[k][j]=='1'){
                    poss = false;
                    break;
                }
            }
            if(poss)
                ans.pb({i, j});
        }
    }
    if(sz(ans)!=n-1)
        print("No");
    vector<vi> adj(n + 1), both(n + 1);
    for(auto& [x,y]: ans){
        adj[x].pb(y);
        both[x].pb(y);
        both[y].pb(x);
    }
    vi vis(n + 1, 0);
    queue<int> q;
    q.push(1);
    vis[1] = 1;
    int taken = 0;
    while(!q.empty()){
        auto node = q.front();
        q.pop();
        taken++;
        for(auto& it: both[node]){
            if(!vis[it]){
                vis[it] = 1;
                q.push(it);
            }
        }
    }
    while(sz(q))
        q.pop();
    if(taken!=n)
        print("No");
    vector<string> chk(n + 1, string(n + 1, '0'));
    rep(i, 1, n) chk[i][i] = '1';
    rep(i,1,n){
        while(sz(q))
            q.pop();
        q.push(i);
        while(sz(q)){
            auto node = q.front();
            q.pop();
            for(auto& it: adj[node]){
                if(chk[i][it]=='0'){
                    chk[i][it] = '1';
                    q.push(it);
                }
            }
        }
    }
    rep(i,1,n) rep(j,1,n){
        if(chk[i][j]!=s[i][j])
            print("No");
    }
    yes;
    for(auto& [x,y]: ans)
        cout << x << " " << y << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}