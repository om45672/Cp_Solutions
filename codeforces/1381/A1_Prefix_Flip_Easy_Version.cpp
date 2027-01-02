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
char comp(char ch){
    if(ch=='1') return '0';
    return '1';
}
// Main Function
void solve() {
    int n; cin>>n;
    string a,b; cin>>a>>b;
    deque<char> dq;
    for(auto& it: a) dq.pb(it);
    bool rev = false,flip = false;
    vi ans;
    for(int i=n-1;i>=0;--i){
        char val = dq.back();
        if(rev) val  = dq.front();
        if(flip) val = comp(val);
        if(val==b[i]){
            if(rev) dq.pop_front();
            else dq.pop_back();
            continue;
        }
        if(rev){
            char opp = dq.back();
            if(flip) opp = comp(opp);
            if(val!=opp){
                ans.pb(0);
                opp = comp(opp);
            }
            dq.pop_back();
        } else {
            char opp = dq.front();
            if(flip) opp = comp(opp);
            if(val!=opp){
                ans.pb(0);
                opp = comp(opp);
            }
            dq.pop_front();
        }
        ans.pb(i);
        flip^=1; rev^=1;
    }
    cout<<ssize(ans)<<" ";
    for(auto& it: ans) cout<<1+it<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}
