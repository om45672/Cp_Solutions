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
vector<pii> ans[3];
int a[100][100];
void flip(int i,int j,int id){
    if(id>=0)
        ans[id].pb({i + 1, j + 1});
    a[i][j] ^= 1;
}
// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    fr(i, 3) ans[i].clear();
    fr(i,n) fr(j,m){
        char ch;
        cin >> ch;
        a[i][j] = ch - '0';
    }
    per(i,n-1,2) per(j,m-1,0) if(a[i][j]==1){
        if(j>0){
            flip(i, j, 0);
            flip(i - 1, j, 1);
            flip(i - 1, j - 1, 2);
        } else{
            flip(i, j, 0);
            flip(i - 1, j, 1);
            flip(i - 1, j + 1, 2);
        }
    }
    per(j,m-1,2) fr(i,2) if(a[i][j]==1){
        flip(i, j, 0);
        flip(i, j - 1,1);
        flip(i ^ 1, j - 1, 2);
    }
    for (int mask = 0; mask < (1 << 4);++mask){
        int gg = 0;
        fr(i,2){
            fr(j,2){
                if(mask&(1<<gg)){
                    flip(i, j, - 1);
                    flip(i ^ 1, j, -1);
                    flip(i, j ^ 1, -1);
                }
                gg++;
            }
        }
        bool poss = 1;
        fr(i, 2) fr(j, 2) if (a[i][j]) poss = 0;
        gg = 0;
        fr(i,2) fr(j,2){
            if(mask&(1<<gg)){
                flip(i, j, -1);
                flip(i ^ 1, j, -1);
                flip(i, j ^ 1, -1);
            }
            gg++;
        }
        if(poss){
            gg = 0;
            fr(i,2) fr(j,2){
                if(mask&(1<<gg)){
                    flip(i, j, 0);
                    flip(i ^ 1, j, 1);
                    flip(i, j ^ 1, 2);
                }
                gg++;
            }
            break;
        }
    }
    cout << sz(ans[0]) << '\n';
    fr(i, sz(ans[0])) fr(j, 3) cout << ans[j][i].ff << " " << ans[j][i].ss << " \n"[j == 2];
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}