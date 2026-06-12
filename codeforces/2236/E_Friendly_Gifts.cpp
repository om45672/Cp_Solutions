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
int last[3005][6005], first[3005][6005];
void chkmin(int& a,int b){
    a = min(a, b);
}
void chkmax(int& a,int b){
    a = max(a, b);
}
// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n);
    fr(i, n) cin >> a[i];
    int len = n >> 1;
    if(n==1)
        print(0);
    fr(i, len + 1) fr(j, n + 1) last[i][j] = LINF,first[i][j]=-LINF;

    vi vis(n + 1, 0);
    int cnt = 0;

    fr(i,n){
        int mini = a[i], maxi = a[i];
        cnt++;
        rep(j,i,n-1){
            if(vis[a[j]]==cnt)
                break;
            vis[a[j]] = cnt;
            mini = min(mini,a[j]);
            maxi = max(maxi, a[j]);
            int l = j - i;
            if(maxi-mini==l){
                if(l+1<=len){
                    chkmin(last[l+1][mini], j);
                    chkmax(first[l+1][mini], i);
                }
            }
        }
    }
    int res = 0;
    per(i,len,1){
        for (int j = 1; (j + 2 * i - 1) <=n;++j){
            if(last[i][j]<LINF and first[i][j+i]>-LINF){
                if(last[i][j]<first[i][j+i])
                    print(i);
            } 
            if(last[i][j+i]<LINF and first[i][j]>-LINF){
                if(last[i][j+i]<first[i][j])
                    print(i);
            }
        }
    }
    print(0);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}