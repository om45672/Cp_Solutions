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
void solve(const string& s,const string& t,int val){
    char ch = val ? '1' : '0';
    char comp = val ? '0' : '1';
    string res = "";
    vi cnt1, cnt2;
    int curr = 0;
    for(auto& it: s){
        if(it==ch){
            cnt1.pb(curr);
            curr = 0;
        } else
            curr++;
    }
    cnt1.pb(curr);
    curr = 0;
    for(auto& it: t){
        if(it==ch){
            cnt2.pb(curr);
            curr = 0;
        } else
            curr++;
    }
    cnt2.pb(curr);
    cnt1.resize(n);
    cnt2.resize(n);
    fr(i,n){
        while(cnt1[i]--)
            res += comp;
        while(cnt2[i]--)
            res += comp;
        res += ch;
    }
    int nth = -1;
    curr = 0;
    for (int i = 0; i < 2 * n;++i){
        if(s[i]==ch){
            curr++;
            if(curr==n){
                nth = i;
                break;
            }
        }
    }
    for (int i = nth + 1; i <2*n;++i)
        res += s[i];
    nth = -1, curr = 0;
    for (int i = 0; i < 2 * n;++i){
        if(t[i]==ch){
            curr++;
            if(curr==n){
                nth = i;
                break;
            }
        }
    }
    for (int i = nth + 1; i < 2 * n;++i)
        res += t[i];
        cout << res << '\n';
}
// Main Function
void solve() {
    cin >> n;
    string a, b, c;
    cin >> a >> b >> c;
    vi freq = {0, 0, 0};
    if(count(all(a),'1')>=n)
        freq[0] = 1;
    if(count(all(b),'1')>=n)
        freq[1] = 1;
    if(count(all(c),'1')>=n)
        freq[2] = 1;
    
    if(freq[0]==freq[2])
        solve(a, c,freq[0]);
    else if(freq[0]==freq[1])
        solve(a, b, freq[0]);
    else
        solve(b, c, freq[1]);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}