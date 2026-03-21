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

// Main Function
void solve() {
    int r, g, b;
    cin >> r >> g >> b;
    string col = "RGB";
    vi v = {r, g, b};
    string ans = "";
    while(1){
        int maxi = -1;
        fr(i,3){
            if(!v[i])
                continue;
            if(!ans.empty() and ans.back()==col[i])
                continue;
            if(sz(ans)>=3 and ans[sz(ans)-3]==col[i])
                continue;
            if(maxi==-1 or v[i]>v[maxi]){
                maxi = i;
            }
            else if(v[i]==v[maxi]){
                if(sz(ans)>=2 and ans[sz(ans)-2]==col[i])
                    maxi = i;
            }
        }
        if(maxi==-1)
            break;
        ans += col[maxi];
        v[maxi]--;
    }
    cout<<ans << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}