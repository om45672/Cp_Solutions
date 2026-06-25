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
int ask(vi& a){
    assert(sz(a) == 100);
    cout << "? ";
    for(auto& it: a)
        cout << it << " ";
    cout << endl;
    cout.flush();
    int x;
    cin >> x;
    return x;
}
void result(int x){
    cout << "! " << x << endl;
    cout.flush();
    exit(0);
}
vector<string> s;
void gen(string& curr){
    if(sz(curr)==7){
        s.pb(curr);
        return;
    }
    curr += '0';
    gen(curr);
    curr.pop_back();
    curr += '1';
    gen(curr);
    curr.pop_back();
}
const int FULL = (1 << 7) - 1;
// Main Function
void solve() {
    vi first,second;
    rep(i,1,100){
        int num = 0;
        fr(j, 7) if (s[i][j] == '1') num += (1 << j);
        first.pb(num);
        second.pb(num << 7);
    }
    int f = ask(first);
    f >>= 7;
    f &= FULL;
    f <<= 7;
    int s = ask(second)&FULL;
    f |= s;
    result(f);
}

signed main() {
    OmPatel();
    int _ = 1;
    string str = "";
    gen(str);
    while (_-- > 0) solve();
    return 0;
}