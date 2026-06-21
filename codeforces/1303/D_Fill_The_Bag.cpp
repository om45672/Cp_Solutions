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
int n,m;
vi a;
// Main Function
void solve() {
    cin >> m >> n;
    vi freq(61, 0);
    a.resize(n);
    int sum = 0;
    fr(i,n){
        cin >> a[i];
        sum += a[i];
        freq[(int)log2(a[i])]++;
    }
    if(sum<m)
        print(-1);
    int i = 0, res = 0;
    while(i<60){
        if(m&(1LL<<i)){
            if(freq[i]>0){
                freq[i]--;
            } else{
                while(i<60 and freq[i]==0){
                    i++;
                    res++;
                }
                freq[i]--;
                continue;
            }
        }
        freq[i + 1] += freq[i] / 2;
        i++;
    }
    print(res);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}