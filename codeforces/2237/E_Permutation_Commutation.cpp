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

// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n + 1), b(n + 1), freq(n + 1, 0);
    rep(i, 1, n) cin >> a[i];
    rep(i, 1, n) cin >> b[i];
    queue<int> q;
    rep(i,1,n){
        if(b[i]!=-1)
            q.push(i);
    }
    while(!q.empty()){ // forced moves
        auto node = q.front();
        q.pop();
        if(b[a[node]]==-1){
            b[a[node]] = a[b[node]];
            q.push(a[node]);
        } else if(b[a[node]]!=a[b[node]])
            print("NO");
    }
    rep(i,1,n){
        if(b[i]!=-1){
            freq[b[i]]++;
            if(freq[b[i]]>1)
                print("NO");
        }
    }
    // free moves;
    /*
        <=> calc for each cycle seperately
    */
    vector<vi> cycles;
    vi id(n + 1, -1), vis(n + 1, 0);
    rep(i,1,n){
        if(!vis[i]){
            vi curr;
            int idx = i;
            while(!vis[idx]){
                vis[idx] = 1;
                curr.pb(idx);
                idx = a[idx];
            }
            for(auto& it: curr)
                id[it] = sz(cycles);
            cycles.pb(curr);
        }
    }
    vi used(sz(cycles), 0);
    rep(i, 1, n) if (b[i] != -1) used[id[b[i]]] = 1;

    vector<set<pii>> st(n + 1);
    fr(i,sz(cycles)){
        if(!used[i]){
            for(auto& it: cycles[i])
                st[sz(cycles[i])].insert({it, i});
        }
    }

    rep(i,1,n){
        if(b[i]==-1){
            int s = sz(cycles[id[i]]);
            if(st[s].empty())
                print("NO");
            auto it = begin(st[s]);
            int sm = it->ff;
            int curr_id = it->ss;
            int x = i, y = sm;
            fr(i,s) b[x] = y,x = a[x],y = a[y];
            for(auto& it: cycles[curr_id])
                st[s].erase({it, curr_id});
        }
    }
    rep(i, 1, n) if (b[i] == -1) print("NO");
    yes;
    rep(i, 1, n) cout << b[i] << " \n"[i == n];
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}