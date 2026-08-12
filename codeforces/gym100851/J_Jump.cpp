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
int ask(string& s){
    cout<<s<<endl;
    int x; cin>>x;
    return x;
}
// Main Function
void solve() {
    int n; cin>>n;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    string s(n,'0');
    for(int i=0;i<498;++i){
        for(auto& it: s){
            it = '0'+(rng()%2);
        }
        int x = ask(s);
        if(x==n){
           cout<<s<<endl; return;
        } else if(x==n/2){
            break;
        }
    }
    auto f = [&](char ch)->char{
        if(ch=='0') return '1';
        return '0';
    };
    vi diff;
    for(int i=1;i<n;++i){
        s[0] = f(s[0]);
        s[i] = f(s[i]);
        int x = ask(s);
        if(x==n){
            cout<<s<<endl;
            return; 
        } else if(x==n/2) diff.pb(i);
        s[0] = f(s[0]);
        s[i] = f(s[i]);
    }
    for(auto& it: diff) s[it] = f(s[it]);
    if(ask(s)==n){
        cout<<s<<endl;
        return ;
    }
    for(auto& it: s) it = f(it);
    cout<<s<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}