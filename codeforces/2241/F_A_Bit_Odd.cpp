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

int n;
string s;
// Main Function
void solve() {
    cin >> n;
    cin>>s;
    vi a(n);
    fr(i, n) a[i] = (s[i] == '1' ? 1 : 0);
    while(!a.empty() and a.back()==1)
        a.pop_back();
    // debug(a);
    if(a.empty())
        print("Bob");
    int one = count(all(a), 1);
    if(one==0)
        print("Bob");
    if(one&1)
        print("Alice");
    if(a.back()!=a[sz(a)-2])
        print("Alice");
    // upper part is correct
    bool start = 0;
    n = sz(a);
    fr(i,n){
        if(a[i]==0 and !start){
            continue;
        }
        start = 1;
        int j = i;
        while(j<n and a[i]==a[j])
            j++;
        if((j-i)&1)
            print("Alice");
        i = j - 1;
    }
    print("Bob");
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}