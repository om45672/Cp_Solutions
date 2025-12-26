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
int n; 
vector<string> a;
const int MAXN = 1e6+5;
int nxt[MAXN][26];
int cnt[MAXN];
int nodes = 1;
inline void insert(const string& s){
    int curr = 0;
    for(auto& ch: s){
        int c = ch-'a';
        if(!nxt[curr][c]) nxt[curr][c] = nodes++;
        curr = nxt[curr][c];
        cnt[curr]++;
    }
}

// Main Function
void solve() {
    cin>>n;
    a.resize(n);
    int sum =0;
    fr(i,n){
        cin>>a[i];
        sum+=sz(a[i]);
        insert(a[i]);
    }
    int overlap =0;
    for(auto& s: a){
        int curr =0;
        for(int i=sz(s)-1;i>=0;--i){
            int c = s[i]-'a';
            if(!nxt[curr][c]) break;
            curr = nxt[curr][c];
            overlap+=cnt[curr];
        }
    }
    cout<<2LL*n*sum-2LL*overlap<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}