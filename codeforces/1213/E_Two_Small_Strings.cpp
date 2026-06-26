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
    string s,t;
    cin >> s >> t;
    yes;
    if(s==t){
        string res = "";
        if(s[0]==s[1]){
            fr(i, n) cout << "abc";
            cout << '\n';
        } else{
            for(auto& ch: {'a', 'b', 'c'}){
                if(ch==s[0])
                    continue;
                fr(i, n) res += ch;
            }
            fr(i, n) res += s[0];
            cout << res << '\n';
        }
    }else if(s[0]==t[0]){
        string res = "";
        if(s[0]==s[1] or t[0]==t[1]){
            string rep="";
            rep += s[0];
            for(auto& ch: {'a', 'b', 'c'}){
                if(ch==s[1] or ch==t[1]) continue;
                rep += ch;
            }
            for(auto& ch: {'a', 'b', 'c'}){
                if(ch==rep[0] or ch==rep[1]) continue;
                fr(i, n) res += ch;
            }
            fr(i, n) res += rep;
        } else{
            for(auto& ch: {'a', 'b', 'c'}){
                if(ch==s[0])
                    continue;
                fr(i, n) res += ch;
            }
            fr(i, n) res += s[0];
        }
        cout << res << '\n';
    } else if(s[1]==t[1]){
        reverse(all(s));
        reverse(all(t));
        string res = "";
        if(s[0]==s[1] or t[0]==t[1]){
            string rep="";
            rep += s[0];
            for(auto& ch: {'a', 'b', 'c'}){
                if(ch==s[1] or ch==t[1]) continue;
                rep += ch;
            }
            for(auto& ch: {'a', 'b', 'c'}){
                if(ch==rep[0] or ch==rep[1]) continue;
                fr(i, n) res += ch;
            }
            fr(i, n) res += rep;
        } else{
            for(auto& ch: {'a', 'b', 'c'}){
                if(ch==s[0])
                    continue;
                fr(i, n) res += ch;
            }
            fr(i, n) res += s[0];
        }
        reverse(all(res));
        cout << res << '\n';
    } else{
        string res = "";
        if(s[0]==s[1] or t[0]==t[1]){
            for(auto& ch: {'a', 'b', 'c'}){
                if(ch==s[0] or ch==t[0])
                    continue;
                fr(i, n) res += ch;
            }
            fr(i, n) res += s[0], res += t[0];
        } else{
            if((s[0]==t[1]) and (s[1]==t[0])){
                fr(i, n) res += s[0];
                for(auto& ch: {'a', 'b', 'c'}){
                    if(ch==s[0] or ch==t[0])
                        continue;
                    fr(i, n) res += ch;
                }
                fr(i, n) res += t[0];
            } else if(s[0]==t[1]){
                fr(i, n) res += s[0];
                fr(i, n) res += t[0];
                fr(i, n) res += s[1];
            } else{
                fr(i, n) res += t[0];
                fr(i, n) res += s[0];
                fr(i, n) res += t[1];
            }
        }
        cout << res << '\n';
    }

}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}