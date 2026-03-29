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

int invar1(string& s){
    int ans = 0;
    int n = sz(s);
    rep(i,1,n-1){
        if(s[i]==')' and s[i-1]=='(')
            ans++;
    }
    return ans;
}
int invar2(string& s){
    int n = sz(s);
    vi pref(n);
    int curr = 0;
    fr(i,n){
        curr += (s[i] == '(' ? 1 : -1);
        pref[i] = curr;
    }
    vi mini((n / 2) + 1, LINF);
    int mid = (n / 2) - 1;
    int cmini = LINF;
    per(i,mid,0){
        cmini = min({cmini,
                     pref[i],
                     pref[n - i - 2]});
        mini[i] = cmini;
    }
    int ans = 0;
    fr(i,n/2){
        if(s[i]=='(' and s[n-i-1]==')' and mini[i]>=i+1)
            ans = i + 1;
        else
            break;
    }
    return ans;
}
// Main Function
void solve() {
    int n;
    cin >> n;
    string s, t;
    cin >> s >> t;
    if(s==t)
        print("YES");

    if(invar1(s)==invar1(t) and invar2(s)==invar2(t))
        yes;
    else
        no;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}