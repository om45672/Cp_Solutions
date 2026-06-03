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
string bin(int x){
    string s;
    while(x){
        s.pb((x & 1) + '0');
        x >>= 1;
    }
    reverse(all(s));
    return s;
}
// Main Function
void solve() {
    int x, y;
    cin >> x >> y;
    string sx = bin(x),sy=bin(y);
    if(x==y)
        print("YES");
    string s1 = sx, s2 = sx;
    s1.pb('1');
    while(s2.back()=='0')
    s2.pop_back();

    vector<string> poss = {s1,s2};
    auto temp = s1;
    reverse(all(temp));
    poss.pb(temp);
    temp = s2;
    reverse(all(temp));
    poss.pb(temp);
    int n = sz(sy);
    for(auto& s: poss){
        if(sy.find(s)==string::npos)
            continue;
        fr(i,n){
            if(sy.substr(i,sz(s))==s){
                bool flag = 1;
                fr(j,i){
                    if(sy[j]=='0'){
                        flag = 0;
                        break;
                    }
                }
                for (int j = i + sz(s); j < n;++j){
                    if(sy[j]=='0'){
                        flag = 0;
                        break;
                    }
                }
                if(flag)
                    print("YES");
            }
        }
    }
    print("NO");
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}