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

int cnt(int m,int i){
    int ans = 0;
    vi zero(31, 0);
    int z = 0;
    fr(j,31){
        if(!((i>>j)&1))
            z++;
        zero[j] = z;
    }
    per(j,30,0){
        if((m>>j)&1){
            int free = (j > 0) ? zero[j - 1] : 0;
            ans += (1LL << free);
            if((i>>j)&1)
                return ans;
        }
    }
    return 1 + ans;
}

// Main Function
void solve() {
    int x1, x2;
    cin >> x1 >> x2;
    int best = 0, mini = LINF;
    for (int i = 0; i < (1LL << (64 - __builtin_clzll(x1)));++i){
        if(i>(x1-1))
            continue;
        int diff = x2 - 1 - i;
        int find = diff < 0 ? -1 : diff / 2;
        int freq = 0;
        if(find>=0){
            int ways = cnt(find, i);
            freq = (1LL << __builtin_popcountll(i)) * ways;
        }
        if(freq<mini){
            mini = freq;
            best = i;
        }
        if(mini == 0)
            break;
    }
    cout << best + 1 << " " << x1 << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}