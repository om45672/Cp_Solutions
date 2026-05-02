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
int b;
const int N = 2e5 + 5;
int a[N];
// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    b = sqrt(n) + 1;
    vi block(n + 2, 0);
    rep(i, 1, n){
        cin >> a[i];
        block[i] = (i-1)/ b;
    }
    vi nxt(n + 2), cnt(n + 2,0);
    auto re_calc = [&](int blk) -> void {
        int l = blk*b+1;
        int r = min(n, (blk + 1) * b);
        per(i,r,l){
            int j = i + a[i];
            if(j>n){
                nxt[i] = n + 1;
                cnt[i] = 1;
            } else if(block[j]!=block[i]){
                nxt[i] = j;
                cnt[i] = 1;
            } else{
                nxt[i] = nxt[j];
                cnt[i] = cnt[j] + 1;
            }
        }
    };
    rep(i,0,block[n]){
        re_calc(i);
    }
    fr(i,m){
        int t;
        cin >> t;
        if(t==0){
            int p, val;
            cin >> p >> val;
            a[p] = val;
            re_calc(block[p]);
        } else{
            int p;
            cin >> p;
            int idx = p, ans = 0;
            while(idx<=n){
                if(nxt[idx]>n){
                    while(idx+a[idx]<=n){
                        idx += a[idx];
                        ans++;
                    }
                    ans++;
                    cout << idx << " " << ans << endl;
                    break;
                }
                ans += cnt[idx];
                idx = nxt[idx];
            }
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}