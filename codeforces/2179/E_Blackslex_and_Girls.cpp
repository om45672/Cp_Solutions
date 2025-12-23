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
#define mp make_pair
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
    int n,x,y; cin>>n>>x>>y;
    string s; cin>>s;
    vi p(n);
    int sum = 0;
    fr(i,n){
        cin >> p[i];
        sum += p[i];
    }

    int req_a = 0;
    int req_b = 0;
    bool geta = 0;
    bool getb = 0;

    fr(i,n){
        int  req = p[i] / 2 + 1;
        if (s[i] == '0') {
            req_a += req;
            geta = true;
        } else {
            req_b += req;
            getb = true;
        }
    }
    if (x < req_a || y < req_b) {
        no;
        return;
    }
    if (x + y < sum) {
        no;
        return;
    }
    if (!getb) { 
        if (y > x - n) {
            no;
            return;
        }
    }
    if (!geta) {
        if (x > y - n) {
            no;
            return;
        }
    }
    yes;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}